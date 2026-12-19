# Decisions (Architecture Decision Records)

Significant decisions with lasting consequences, newest last. Format:
context → decision → consequences → status. Verified against the code and CI
history before recording.

---

## ADR-SE-1: In-memory, immutable-after-build engine; simplicity over scale

- **Status:** Accepted (v1.0.0; reaffirmed v1.1.0)
- **Context:** Alternatives: on-disk index with incremental updates,
  persistent segments, top-k heaps during scoring.
- **Decision:** Load `./data/` once; build all structures in memory; engine
  is immutable afterward; score the full candidate set and sort.
- **Consequences:** (+) Concurrent web queries need no locks (read-only
  structures); code stays readable; startup is the only index cost. (−) No
  incremental indexing; restart re-reads everything; memory envelope bounds
  corpus size ([spec-data.md](spec-data.md) §4). All are documented scope
  boundaries.
- **Related:** [plan.md](plan.md) §2.

## ADR-SE-2: Deduped postings + smoothed IDF (the correctness pair)

- **Status:** Accepted (v1.1.0)
- **Context:** v1.0 had two compounding scoring defects: repeated terms
  inflated document frequency (duplicate postings), and textbook
  `log(N/df)` IDF went negative/zero for common terms.
- **Decision:** (1) dedupe per-document tokens before inserting postings;
  (2) adopt smoothed IDF `ln(1 + N/(1+df))`.
- **Consequences:** (+) Scores are always positive; ranking is stable and
  explainable; ordering matches the documented worked example. (−) Rankings
  changed for corpora where the old bugs had distorted them — versioned as
  MINOR with the change called out in [changelog.md](changelog.md).
- **Related:** [spec-engine.md](spec-engine.md) §2–3; research basis R1
  ([research-log.md](research-log.md)).

## ADR-SE-3: BM25 and UTF-8 tokenization — PROPOSED (decision needed)

- **Status:** Proposed (2026-12-19, documentation pass)
- **Context:** BM25 (saturation + length normalization) usually outperforms
  raw TF-IDF; the ASCII tokenizer mishandles non-ASCII corpora. Both are real
  improvements with real costs.
- **Proposal:**
  - BM25 as an engine option (default off) — but it changes same-corpus
    ordering ⇒ MAJOR per [spec-delivery.md](spec-delivery.md) §6, and it
    complicates the "textbook TF-IDF" teaching story.
  - UTF-8 tokenization via a decoder + Unicode case folding (hand-rolled vs
    utfcpp dependency — the dependency question is part of this ADR).
- **Recommendation:** UTF-8 first (correctness), BM25 second (quality), both
  behind defaults preserving current behavior.
- **Decision needed from:** repo owner. No action taken in this docs pass.

## ADR-SE-4: Makefile over CMake

- **Status:** Accepted (v1.1.0 — the placeholder CMakeLists was removed)
- **Context:** v1.0 shipped both a CMakeLists (referencing a non-existent
  Crow path) and a Makefile (placeholder `/path/to/crow/include`).
- **Decision:** Single Makefile; Crow location via overridable `CROW_INCLUDE`;
  dependency tracking via `-MMD`.
- **Consequences:** (+) No generator step; the build file is fully readable;
  one source of truth. (−) No IDE project generation, no multi-config builds
  — acceptable for a two-binary project; revisiting CMake is trivial if the
  target count grows.
- **Related:** [spec-backend.md](spec-backend.md) §4.

## ADR-SE-5: Start tagging releases (PROPOSED)

- **Status:** Proposed (2026-12-19, documentation pass)
- **Context:** No git tags/releases exist; [changelog.md](changelog.md)
  references compare links that don't resolve yet.
- **Proposal:** Tag the current state `v1.1.0` and publish a GitHub release
  with the changelog notes; tag future versions at the release checklist step
  ([spec-delivery.md](spec-delivery.md) §5).
- **Consequences:** (+) Compare links work; downgrades/rollbacks become
  addressable. (−) None of substance.
- **Decision needed from:** repo owner. No action taken in this docs pass.

## ADR-SE-6: Warnings visible, not fatal (no `-Werror`)

- **Status:** Accepted (v1.1.0 CI design)
- **Context:** `-Werror` forces hygiene but lets new compiler versions break
  previously-green builds over newly-added warnings.
- **Decision:** Build with `-Wall -Wextra` and read the logs; do not fail on
  warnings in CI.
- **Consequences:** (+) Toolchain updates don't brick the pipeline; warnings
  stay visible. (−) A new warning can linger until noticed — mitigated by
  keeping the codebase small.
- **Related:** [spec-ci.md](spec-ci.md) §3.
