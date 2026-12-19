# Spec — Data (spec-data)

The in-memory data model: what is indexed, how it is structured, and the
resource envelope.

## 1. Document set

| Structure | Type | Content |
|---|---|---|
| `documentNames` | `vector<string>` | display name per document (real path from CLI/web, or generated `docN.txt` via the names-less overload) |
| `documents` | `vector<string>` | raw document text (indexed position = doc id) |
| `loweredDocuments` | `vector<string>` | lowercased copy — the corpus for phrase search |
| `termFrequencies` | `vector<unordered_map<string,double>>` | per-doc TF map (term → normalized frequency) |
| `invertedIndex` | `unordered_map<string, vector<int>>` | term → **sorted, deduplicated** doc-id posting list |
| `idfScores` | `unordered_map<string, double>` | term → precomputed smoothed IDF |

Doc id = position in the input vectors. All structures are built in one
`indexDocuments()` call; the engine is **immutable after indexing** (no
incremental add/remove — declared scope boundary).

## 2. Index build pipeline

```mermaid
flowchart LR
    Raw["documents (raw text)"] --> T["tokenize: split, strip punct, lowercase, drop empties"]
    T --> U["dedupe per doc (unordered_set)"]
    U --> II["invertedIndex: term -> sorted doc ids"]
    T --> TF["termFrequencies: count / doc length"]
    Raw --> LD["loweredDocuments (phrase search)"]
    II --> IDF["idfScores: ln(1 + N/(1+df))"]
```

Order guarantees:
- Posting lists are **sorted ascending** by doc id (built by iterating docs in
  order) — enables deterministic iteration during search.
- Dedup happens **before** insertion (`unordered_set` per doc) — the v1.1.0
  fix for inflated document frequencies ([changelog.md](changelog.md)).

## 3. What is stored vs. derived

| Stored | Derived on query |
|---|---|
| raw text, lowered text, TF maps, posting lists, IDF | scores (`Σ tf·idf`), result ordering |

Nothing is persisted to disk: index and corpus live and die with the process
([plan.md](plan.md) §2). Documents are read once at startup from `./data/`
(regular files only, sorted by path for deterministic doc-id assignment).

## 4. Memory & scale envelope

Rough per-corpus cost (educational scale — thousands of small docs):

| Component | Cost driver |
|---|---|
| `documents` + `loweredDocuments` | 2× corpus bytes |
| `termFrequencies` | O(unique terms per doc) map entries |
| `invertedIndex` | O(vocabulary × avg postings) ints |
| `idfScores` | O(vocabulary) doubles |

Practical ceiling before discomfort: ~10⁵ short documents or ~10⁸ corpus
bytes on a laptop. Beyond that, persistence + disk-backed postings would be
required — explicitly out of scope ([plan.md](plan.md) §2,
[decisions.md](decisions.md) ADR-SE-1).

## 5. Source of documents

| Interface | Source | Naming |
|---|---|---|
| CLI | every regular file under `./data/` (sorted path order) | real path string |
| Web server | same | same |
| Library (`indexDocuments(docs)`) | caller-provided vector | generated `docN.txt` |
| Library (`indexDocuments(names, docs)`) | caller-provided, parallel vectors | caller's names |

`Utils::getFilesInDirectory` filters to regular files (skips directories and
symlinks-to-dirs via `entry.is_regular_file()`), sorts paths for deterministic
order, and returns empty (not throw) for a missing dir.

## 6. Encoding

Documents are treated as bytes; tokenization is ASCII-oriented (documented
limitation with a researched upgrade path — [roadmap.md](roadmap.md) §1,
[spec-i18n.md](spec-i18n.md) §3). Files are read in binary mode; no BOM or
encoding conversion is attempted.
