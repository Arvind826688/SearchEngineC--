# Spec — Engine (spec-engine)

The retrieval engine: tokenizer, inverted index, TF-IDF scoring, phrase
search, and complexity.

## 1. Tokenizer (`Indexer::tokenize`)

1. Split on whitespace (`stringstream >>`).
2. Erase non-alphanumeric bytes (`std::isalnum`, unsigned-char safe).
3. Lowercase ASCII (`std::tolower`).
4. Drop empty results (pure-punctuation tokens like `!!!` or `---` vanish).

Properties: deterministic; a word's indexed form equals its query form (same
function used for both); numbers survive (`123` is a token).

## 2. Inverted index (`Indexer::createInvertedIndex`)

```
for each doc i:  unique = set(tokenize(doc_i))
                 for term in unique: index[term].push_back(i)
```

- **One posting per (term, doc)** — dedup via `unordered_set` before insert
  (the v1.1.0 fix; inflated `df` previously corrupted scores —
  [decisions.md](decisions.md) ADR-SE-2).
- Posting lists come out **sorted** (docs iterate in order).
- Empty index if the corpus has no alphanumeric content.

## 3. Scoring model

### TF (term frequency)
`tf(term, doc) = count(term in doc) / total tokens in doc` — length-
normalized, **precomputed per doc at index time** (v1.1.0 replaced the old
O(doc) re-tokenization per (term, doc) pair that made queries O(n²)).

### IDF (smoothed, always positive)
```
idf(term) = ln(1 + N / (1 + df(term)))
```
- `N` = total documents; `df` = documents containing the term.
- Chosen over the textbook `log(N/df)` because that form goes **negative**
  for terms in >N/2 docs and 0 for ubiquitous terms — killing useful scoring
  signals ([research-log.md](research-log.md) R1: scikit-learn's
  `smooth_idf` family uses the same +1 smoothing to prevent zero divisions).
- Present in every doc ⇒ `ln(1 + N/(1+N)) = ln((N+1)/(N+2))·…` small but
  strictly positive.

### Word query
`score(doc) = Σ over query terms present: tf(term, doc) × idf(term)`
Terms not in the index are skipped; docs accumulate across terms; a doc
matching more query terms (or rarer ones) ranks higher.

### Phrase query (`"quoted"`)
Lowercased exact substring match over `loweredDocuments`; matching docs score
**1.0** (unranked within the match set — deterministic by name). Empty quoted
phrases return nothing.

### Ordering
Score descending; ties broken by document name ascending — the sort is
deterministic regardless of hash-map iteration order (tested).

## 4. Search flow

```mermaid
flowchart TD
    Q["query string"] --> P{"quoted?"}
    P -->|yes| PH["scan loweredDocuments for phrase"] --> R["results (score 1.0)"]
    P -->|no| T["tokenize query"]
    T --> L["for each term: posting list lookup"]
    L --> S["accumulate tf*idf per doc"]
    S --> SRT["sort desc score, asc name"]
    SRT --> R
```

## 5. Complexity

| Operation | Complexity |
|---|---|
| `indexDocuments` | O(total corpus tokens) |
| word query | O(terms × postings per term) lookups + O(matches) sort |
| phrase query | O(corpus bytes) substring scan |
| memory | [spec-data.md](spec-data.md) §4 |

No early termination (top-k heaps) — full candidate set is scored and sorted;
at educational scale this is imperceptible and keeps the code clear
([decisions.md](decisions.md) ADR-SE-1).

## 6. Worked example

Corpus:
- a.txt: `the quick brown fox jumps over the lazy dog`
- b.txt: `the quick blue fox`
- c.txt: `dogs and cats`

Query `quick fox`:
- df(quick)=2, df(fox)=2, N=3 → idf ≈ ln(1+3/3)=ln2 ≈ 0.693 (each)
- a.txt: tf(quick)=1/9, tf(fox)=1/9 → 0.077+0.077 ≈ 0.154
- b.txt: tf(quick)=1/4, tf(fox)=1/4 → 0.173+0.173 ≈ 0.347
- **Order: b.txt (0.347) > a.txt (0.154)** — matches the unit test
  (`testTfidfRankingAndQueries`); b wins on density (shorter doc, same terms).

Query `"QUICK BROWN"` → phrase, lowercased `"quick brown"` found in a.txt →
`[(a.txt, 1.0)]`.

## 7. Extension seams (within scope)

- Tokenizer is the single normalization point — stop-words and UTF-8 plug in
  there ([roadmap.md](roadmap.md) §1–2).
- Scoring loop reads precomputed maps — sublinear-TF and L2-norm options hook
  at score accumulation ([roadmap.md](roadmap.md) §4–5).
