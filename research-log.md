# Research Log

Sources consulted and findings applied during the documentation restoration
(2026-12-19). Format: what was researched → what was learned → where it
landed.

## R1 — TF-IDF formulas & smoothing (authoritative)

**Sources:**
- [scikit-learn – Feature extraction (TfidfTransformer)](https://scikit-learn.org/stable/modules/feature_extraction.html) (fetched in full)

**Findings applied:**
- Textbook IDF `log(N/df)` goes negative for terms in >N/2 docs and zero for
  ubiquitous ones — exactly the defect fixed in v1.1.0. sklearn's smoothing
  adds 1 to numerator and denominator: `idf = ln((1+n)/(1+df)) + 1` —
  strictly positive and division-safe.
- DFS-family note: this engine uses the **equivalent smoothed form**
  `ln(1 + N/(1+df))` (positive by construction, same motivation) rather than
  sklearn's exact `+1` offset — the difference is a constant-free variant
  that keeps scores smaller while preserving ordering; documented verbatim in
  [spec-engine.md](spec-engine.md) §3 so nobody mistakes it for the sklearn
  formula.
- `sublinear_tf` (1 + ln tf) and L2 vector normalization are standard,
  optional refinements — recorded as roadmap items with their exact semantics
  ([roadmap.md](roadmap.md) §4–5).
- Stop-word lists are corpus-dependent and can hurt (sklearn documents known
  issues with its own list; [NQY18](https://aclweb.org/anthology/W18-2502)) —
  shaped the opt-in `stopwords.txt` design ([roadmap.md](roadmap.md) §2).

## R2 — BM25 vs TF-IDF

**Sources:**
- [Okapi BM25 – Wikipedia](https://en.wikipedia.org/wiki/Okapi_BM25)
- [Elastic – Practical BM25 (part 2)](https://www.elastic.co/blog/practical-bm25-part-2-the-bm25-algorithm-and-its-variables)
- [MyScale – BM25 vs TF-IDF comparison](https://www.myscale.com/blog/bm25-vs-tf-idf-deep-dive-comparison/)
- [SpotIntel – BM25 explained](https://spotintelligence.com/2026/10/23/bm25/)

**Findings applied:**
- BM25 adds term-frequency saturation (`k1`) and length normalization (`b`) —
  typically outperforms raw TF-IDF on heterogeneous corpora.
- Decision: BM25 is **proposed, not planned** — it would change the project's
  teaching core and its result ordering (a SemVer MAJOR per
  [spec-delivery.md](spec-delivery.md) §6). Recorded as ADR-SE-3 awaiting the
  owner's call ([decisions.md](decisions.md)); the TF-IDF-refinement roadmap
  items (sublinear TF, L2 norm) capture most of BM25's benefit within the
  current model.

## R3 — Stop words in practice

**Sources:**
- scikit-learn user guide §8.2.3.4 (fetched, R1) — "there are several known
  issues in our provided 'english' stop word list"
- [Nothman, Qin & Yurchak 2018 – Stop Word Lists in Free OSS Packages](https://aclweb.org/anthology/W18-2502)

**Findings applied:**
- Popular lists are not one-size-fits-all and may contain informative words
  (e.g. "computer"); inconsistent preprocessing between list and tokenizer
  causes bugs. → The roadmap's stop-word design applies **the project's own
  tokenizer** to `stopwords.txt` and ships it opt-in/empty by default
  ([roadmap.md](roadmap.md) §2).

## R4 — C++ string/tokenization practice

**Sources:**
- Prior art review within the repo (the v1.1.0 engine rewrite) + standard
  library behavior (`std::isalnum`/`tolower` with unsigned char; `stringstream`
  splitting; `unordered_set` dedup).

**Findings applied:**
- Feeding signed chars to `std::tolower` is UB on bytes ≥ 0x80 — the codebase
  consistently casts to `unsigned char` first; codified as a contributor rule
  ([spec-i18n.md](spec-i18n.md) §4).
- `stringstream >>` splits on any whitespace run and skips leading whitespace
  — the tokenizer's semantics rely on it; documented ([spec-engine.md](spec-engine.md) §1).
- `string_view`-based tokenization is the obvious perf upgrade but changes
  ownership semantics; deferred with the UTF-8 work (both touch the same
  function).

## R5 — Crow build requirements

**Sources:**
- CI evidence from this repo: first Crow build failed (`asio.hpp: No such
  file`), fixed by installing `libasio-dev zlib1g-dev` and pinning Crow via a
  tag fallback chain (run 50312743489 → 50312933349).

**Findings applied:**
- Crow is header-only but requires standalone Asio + zlib headers on Ubuntu —
  the exact CI steps and the developer-facing clone recipe in
  [spec-start.md](spec-start.md) §3 and [spec-delivery.md](spec-delivery.md) §3.
- `crow.h` (not `crow_all.h`) is the current canonical include
  ([changelog.md](changelog.md) v1.1.0 "Changed").

## R6 — ADR/changelog/roadmap practice

**Sources:**
- [adr.github.io](https://github.com/architecture-decision-record/architecture-decision-record)
- [Keep a Changelog](https://keepachangelog.com/en/1.0.0/) · [SemVer](https://semver.org/spec/v2.0.0.html)

**Findings applied:**
- ADRs recorded for the choices with lasting consequences (in-memory scope,
  dedup+smoothing, BM25 proposal, Makefile-over-CMake, release tagging,
  -Werror stance) — [decisions.md](decisions.md).
- The v1.1.0 dedup+IDF fix is honestly versioned as MINOR (rankings changed
  for affected corpora) — [spec-delivery.md](spec-delivery.md) §6.

## Accuracy checks performed during restoration

- Verified the scoring math against the actual source before writing
  [spec-engine.md](spec-engine.md) §3/§6 (worked example reproduces
  `testTfidfRankingAndQueries` ordering: b.txt 0.347 > a.txt 0.154).
- Verified the CI run history (failure → success on the asio fix) rather than
  assuming.
- Corrected this restoration's own fetch script (CMakeLists.txt doesn't exist
  in this repo — the build is Makefile-only; the audit noted it and moved on
  without inventing content).
