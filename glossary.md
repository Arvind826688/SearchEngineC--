# Glossary

Terms as used in this project's documentation.

## Retrieval concepts

**Inverted index** — map from term → sorted list of document ids containing
it; the core lookup structure.

**Posting list** — the doc-id list for one term; deduplicated (one entry per
doc) and ascending.

**Posting dedup** — inserting each (term, doc) at most once; without it,
repeated words inflate `df` and corrupt scores (the v1.1.0 fix).

**TF (term frequency)** — occurrences of a term in a doc divided by the
doc's total token count (length-normalized).

**IDF (inverse document frequency)** — `ln(1 + N/(1+df))` here: rarer terms
score higher; smoothing keeps every weight positive. (Textbook `log(N/df)`
goes negative — the reason this project smooths.)

**Smoothed IDF** — the +1/+1 form; see [spec-engine.md](spec-engine.md) §3.
(Cf. scikit-learn's `smooth_idf`, which uses `ln((1+n)/(1+df)) + 1`.)

**TF-IDF** — `tf × idf`, summed over query terms; the ranking function.

**Phrase search** — quoted query (`"quick brown"`) matched as an exact
case-insensitive substring; matches score 1.0.

**Sublinear TF** — optional damping `1 + ln(tf)` so repeated terms don't
dominate ([roadmap.md](roadmap.md) §4).

**L2 normalization** — optional scaling of document vectors to unit length so
long docs don't outrank ([roadmap.md](roadmap.md) §5).

**BM25** — probabilistic ranking successor to TF-IDF (term-frequency
saturation + length normalization); **proposed**, not implemented
([decisions.md](decisions.md) ADR-SE-3).

**Stop words** — frequent low-information words excluded from
indexing/querying; opt-in list in the roadmap.

**Document frequency (df)** — number of documents containing a term.

**Vocabulary** — the set of all indexed terms.

## Components

**SearchEngine** — the engine class: holds documents, index, TF maps, IDF
scores; immutable after `indexDocuments`.

**Indexer** — tokenizer + index builder; also usable standalone.

**Utils** — safe file helpers (`readFile`, `getFilesInDirectory`).

**CLI (`search_engine`)** — interactive front end over `./data/`.

**Web server (`web_server`)** — Crow front end, `GET /search?q=` on :8080.

**Doc id** — position of a document in the input vectors; also its index in
every posting list.

**Escape (HTML)** — `escapeHtml()` converting `& < > " '` to entities before
any dynamic text enters the web response.

## Build & process

**CROW_INCLUDE** — Makefile variable pointing at Crow headers (web target
only).

**`make test`** — builds `test_engine` and runs it plus the CLI smoke tests.

**run_tests.sh** — the smoke script: builds tests, generates a corpus,
asserts ranking/phrase/exit-code contracts.

**Tag fallback chain** — CI's Crow clone sequence (`v1.2.1` → … → `v1.0`)
absorbing upstream tag differences.

**-MMD -MP** — compiler dependency-tracking flags; header edits rebuild the
right objects.

**SemVer (behavioral)** — MAJOR = same-corpus ranking changes; MINOR =
additive options; PATCH = fixes ([spec-delivery.md](spec-delivery.md) §6).

**ADR** — architecture decision record ([decisions.md](decisions.md)).
