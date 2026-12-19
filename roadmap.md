# Roadmap

Future work for **SearchEngineC--**, strictly within the declared scope: a
readable C++17 inverted-index TF-IDF search engine with CLI and web
interfaces over an in-memory `./data/` corpus. Items close gaps within that
scope; anything that turns it into a production IR system (persistence,
crawling, distribution) is out and marked so.

Legend: 🔎 researched (see [research-log.md](research-log.md)) · 🧪 test strategy known · 📄 spec exists

## Next (v1.1.0) — retrieval quality within the TF-IDF model

### 1. UTF-8-aware tokenization 🔎🧪
Today's tokenizer is byte/ASCII-oriented (`std::isalnum`/`std::tolower`).
Multibyte UTF-8 words are indexed as opaque byte soup, splitting on non-ASCII
bytes. Plan: decode UTF-8 during tokenization (hand-rolled decoder or a
single-header lib such as utfcpp — build-size trade-off in ADR-SE-3),
lowercase via proper Unicode case folding for the common ranges.
- Tests: corpus with accented/Cyrillic/CJK words; query returns them ranked.
- Keeps the ASCII fast-path for the common case.

### 2. Configurable stop-word list 🔎🧪
`the`, `a`, `of` dominate IDF-neutral scoring noise for phrase-free queries.
Add an optional `stopwords.txt` next to `./data/` (one word per line, same
tokenization applied) — skipped at index and query time. Empty file ⇒ current
behavior. IR references note stop-word lists are corpus-dependent
([research-log.md](research-log.md) R3 — sklearn's own list carries caveats).
- Tests: with/without list changes ranking order predictably.

### 3. Result limit + snippet context 🧪📄
`search()` returns everything that matches; the CLI/web print all. Add a
`limit` parameter (default 10) and, for the web UI, ±40 characters of context
around the first match (HTML-escaped) — a pure presentation win within the
existing engine.
- Tests: limit honored; snippet contains the term, is escaped.

## Later (v1.2.0) — engine options (still TF-IDF family)

### 4. Sublinear TF scaling (1 + ln tf) 🔎🧪📄
Raw TF lets a 10×-repeated term dominate; `sublinear_tf` (1 + ln) is the
standard damping (sklearn exposes it; [research-log.md](research-log.md) R1).
Behind an engine option, default **off** to keep textbook behavior.
- Tests: same corpus, comparative score assertions.

### 5. L2 vector normalization option 🔎🧪
Classic TF-IDF ranking normalizes document vectors so long docs don't
outrank. Offer `norm=true|false` (default false = current). Score meaning is
documented in [spec-engine.md](spec-engine.md) §3 either way.
- Tests: normalized vs raw ordering on a long-vs-short corpus pair.

### 6. In-memory index introspection 🧪📄
CLI command (`:stats`) printing documents indexed, vocabulary size, and
top-IDF terms — free from existing structures, useful for teaching.

## Explicitly out of scope (do not add without a plan revision)

BM25 and other probabilistic models (proposed as ADR-SE-3, awaiting decision;
trade-offs in [research-log.md](research-log.md) R2) · index persistence /
incremental indexing · crawling or network fetching · distributed/sharded
indexing · authentication/TLS on the web server · languages beyond UTF-8
tokenization (no stemming/lemmatization).

## Release checklist (every version)

1. CI green (build, engine tests, CLI smoke, Crow build, web smoke) — [spec-ci.md](spec-ci.md)
2. [changelog.md](changelog.md) updated (Keep a Changelog)
3. Version noted in changelog; README status line refreshed
4. [commits.md](commits.md) convention respected; docs cross-links intact
