# SE — Project Plan

**SearchEngineC--** — a C++17 inverted-index TF-IDF ranked search engine with
an interactive CLI (`src/main.cpp`) and a Crow HTTP web interface
(`src/web_server.cpp`).

> Status: **Implemented & verified** — 6 engine test groups + CLI smoke tests
> green, CI (build + tests + web-server build + live HTTP smoke) passing.
> See [roadmap.md](roadmap.md) for future work and
> [decisions.md](decisions.md) for architectural reasoning.

---

## 1. Objectives

1. **Implement classic ranked retrieval from scratch**: inverted index →
   TF-IDF scoring → ranked results — the canonical first stop in information
   retrieval, in readable C++17.
2. **Ship two interfaces over one engine**: an interactive CLI for local
   documents and a Crow HTTP endpoint (`GET /search?q=`) — demonstrating one
   core, two front ends.
3. **Be honest about the ranking model**: document the exact formulas
   (smoothed IDF, raw TF, no normalization) so results are reproducible and
   comparable ([spec-engine.md](spec-engine.md) §3).

## 2. Scope

### In scope
- Indexing: whitespace tokenization, punctuation stripping, lowercasing,
  deduplicated posting lists.
- Ranking: TF-IDF with smoothed IDF; phrase search via quoted queries
  (case-insensitive substring); deterministic ordering.
- Storage: in-memory document set loaded from `./data/` at startup.
- CLI: interactive query loop over `./data/` (real file names, `:quit`).
- Web: Crow server on port 8080, `GET /search?q=`, HTML-escaped results.
- Tests: engine unit tests (no framework) + CLI smoke tests + CI covering
  build, tests, and a live web-server smoke.

### Out of scope (explicitly)
- **Persistence** — the index lives in memory; no index files, no incremental
  updates.
- **Advanced IR models** — BM25, stemming, stop-word lists, n-grams,
  fuzzy/typo tolerance.
- **Boolean operators** (AND/OR/NOT), fielded search, result pagination.
- **Authentication/TLS** on the web endpoint; multi-user anything.
- **Scalability claims** — designed for thousands of small documents, not
  web-scale corpora.

## 3. Functional requirements (as implemented)

| # | Requirement | Status | Verified by |
|---|---|---|---|
| FR-1 | Tokenize documents (lowercase, strip punctuation, drop empty tokens) | Implemented | `test_engine.cpp::testTokenizer` |
| FR-2 | Build inverted index with **one posting per doc per term** (deduped) | Implemented | `testIndexDedupesPostings` |
| FR-3 | Rank word queries by TF-IDF (smoothed IDF, positive scores) | Implemented | `testTfidfRankingAndQueries` |
| FR-4 | Unknown/empty/punctuation-only queries return no results | Implemented | `testTfidfRankingAndQueries` |
| FR-5 | Quoted query = exact case-insensitive phrase match, score 1.0 | Implemented | `testPhraseSearch` |
| FR-6 | Default document names overload (`docN.txt`) | Implemented | `testDefaultNamesOverload` |
| FR-7 | Deterministic tie-break (score desc, then name asc) | Implemented | `testDeterministicTieBreak` |
| FR-8 | CLI reads `./data/`, keeps real file names, interactive loop, helpful error when dir missing | Implemented | CLI smoke tests in `run_tests.sh` |
| FR-9 | Web endpoint returns HTML results; 400 without `q` | Implemented | CI smoke step (curl assertions) |
| FR-10 | Engine survives a queried term absent from index | Implemented | covered in ranking test |

## 4. Non-functional requirements

| # | Requirement | Approach |
|---|---|---|
| NFR-1 | Readable C++17, no heavy deps for the CLI | plain `g++`-buildable; only the web server needs Crow |
| NFR-2 | Fast queries at educational scale | precomputed per-doc TF maps + precomputed IDF — O(terms) per query ([spec-engine.md](spec-engine.md) §5) |
| NFR-3 | Deterministic output | sorted posting lists, stable sort with tie-break |
| NFR-4 | HTML safety | all user text escaped before embedding ([security.md](security.md) §4) |
| NFR-5 | CI-verified build on every push | Ubuntu + g++ + pinned Crow; web smoke over real HTTP |

## 5. Architecture at a glance

```mermaid
flowchart LR
    Data["./data/ Documents"] --> Utils["Utils (utils.cpp)"]
    Utils --> Engine["SearchEngine (Inverted Index + TF-IDF)"]
    CLI["CLI (src/main.cpp)"] --> Engine
    Web["Crow HTTP Server :8080 (src/web_server.cpp)"] --> Engine
```

Details: [spec-engine.md](spec-engine.md) (index & scoring), [spec-backend.md](spec-backend.md)
(surfaces & API), [spec-data.md](spec-data.md) (in-memory model).

## 6. Milestones

| Milestone | Status |
|---|---|
| M1 — Tokenizer + deduped inverted index | Done |
| M2 — TF-IDF scoring with smoothed IDF + phrase search | Done |
| M3 — CLI (interactive loop, real names, data-dir guard) | Done |
| M4 — Crow web server with HTML-escaped output | Done |
| M5 — Test suite (6 groups) + `make test` + run_tests.sh | Done |
| M6 — CI: build, tests, pinned Crow fetch, asio/zlib install, web smoke | Done |
| M7 — UTF-8/Unicode tokenization | Planned — [roadmap.md](roadmap.md) |
| M8 — Stop-word list + BM25 option | Proposed (ADR-SE-3) — needs owner decision |

## 7. Risks & mitigations

| Risk | Mitigation |
|---|---|
| ASCII-only tokenizer mangles UTF-8 input | documented limitation ([spec-errors.md](spec-errors.md) §6); `std::tolower` on unsigned chars is byte-safe (no UB), multibyte chars pass through as opaque bytes |
| Crow API churn breaks web build | CI pins a Crow tag with fallback chain; asio/zlib installed explicitly |
| Memory growth with corpus size | documented envelope ([spec-data.md](spec-data.md) §4); in-memory is a declared scope boundary |
| Flaky web smoke on slow runners | 4 s settle time + explicit curl assertions; grep-based |
