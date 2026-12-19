# Changelog

All notable changes to this project are documented in this file.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1.0] — 2026-12-18

### Fixed
- **Duplicate postings corrupted IDF** — a term appearing *k* times in one
  document entered the index *k* times, inflating document frequency and
  skewing scores. Posting lists are now deduplicated per document
  (`testIndexDedupesPostings`).
- **Negative IDF scores** — the previous formula `log(N/(1+df))` yields
  negative weights for terms in over half the documents (and log(1)=0 at N=df).
  Replaced with the standard **smoothed IDF** `ln(1 + N/(1+df))`, always
  positive (matches scikit-learn's smooth-idf family;
  [research-log.md](research-log.md) R1).
- **Fabricated document names** — results reported `docN.txt` regardless of
  the actual file. New `indexDocuments(names, contents)` overload preserves
  real file names (CLI and web server use it); old overload kept with
  generated names.
- **Per-query TF recomputation (O(n²) queries)** — term frequencies are now
  precomputed per document at index time; `calculateTF` is an O(1) map lookup.
- **Path traversal & robustness in `Utils`** — `getFilesInDirectory` returns
  regular files only, sorted, and no longer throws on a missing directory;
  `readFile` returns empty on failure.
- **Non-interactive CLI** — replaced the single-shot prompt with an
  interactive loop (`:quit`/`:q`/`quit`/`exit`), a startup banner, and a
  helpful error (exit 1) when `./data/` is missing or empty.
- **HTML injection in web results** — query and document names are HTML-
  escaped (`&<>"'`) before embedding in responses.
- **Placeholder Crow include path** — Makefile's `/path/to/crow/include`
  replaced by an overridable `CROW_INCLUDE` variable (default
  `-I$(HOME)/.local/include`).
- **C++11 init-capture in tests** — replaced with a plain capture (the
  project targets C++17 but the test utility stays portable).

### Added
- **Phrase search hardening** — quoted queries are case-insensitive, skip
  empty phrases, and score 1.0 (existing behavior, now specified and tested).
- **Deterministic ordering** — results sort by score descending, ties broken
  by document name ascending (tested).
- **Test suite** — `test_engine.cpp` with 6 test groups (tokenizer, index
  dedup, TF-IDF ranking & edge queries, phrase search, name overload,
  tie-break) + `run_tests.sh` CLI smoke tests (delivery, phrase, missing-data
  exit code); `make test` target.
- **CI workflow** — build CLI, run tests + smoke, fetch pinned Crow (tag
  fallback chain), install asio/zlib, build web server, live HTTP smoke test
  of `GET /search?q=` (results + 400-on-missing-q). Green in run
  [50312933349](https://github.com/Arvind826688/SearchEngineC--/actions/runs/50312933349).
- **LICENSE** (MIT), `.gitignore` (build artifacts + `data/`), rewritten
  README (build, web-server quick start with pinned Crow clone, testing
  section), documentation system (22 files).

### Changed
- Makefile: `-Wall -Wextra -O2`, dependency tracking (`-MMD`), `test` target,
  `clean` removes `test_engine` and generated `data/`.
- `crow_all.h` include replaced with `crow.h` (modern Crow header).

## [1.0.0] — 2026-12-18 (initial implementation)

### Added
- Inverted index + TF-IDF ranked search over an in-memory document set.
- CLI reading `./data/` with a single query prompt.
- Crow HTTP server (`GET /search?q=` on port 8080).
- Basic Makefile with `search_engine` and `web_server` targets.

[1.1.0]: https://github.com/Arvind826688/SearchEngineC--/compare/v1.0.0...v1.1.0
[1.0.0]: https://github.com/Arvind826688/SearchEngineC--/releases/tag/v1.0.0
