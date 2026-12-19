# Play Listing — Hands-on Scenarios

Guided, self-verifying scenarios for SearchEngineC--. Each play: goal, steps,
expected outcome, and the test that automates the same behavior.

## Play 1 — First search (90 seconds)

- **Goal:** ranked retrieval over your own files.
- **Steps:**
  ```bash
  make search_engine
  mkdir -p data
  printf 'the quick brown fox jumps over the lazy dog' > data/a.txt
  printf 'the quick blue fox' > data/b.txt
  printf 'dogs and cats' > data/c.txt
  ./search_engine
  ```
  Query: `quick fox`
- **Expected:**
  ```
  2 result(s):
    ./data/b.txt | score: 0.346574
    ./data/a.txt | score: 0.154307
  ```
  b.txt outranks a.txt — same terms, shorter doc (density).
- **Automated by:** `testTfidfRankingAndQueries`; worked math in
  [spec-engine.md](spec-engine.md) §6.

## Play 2 — Phrase vs words

- **Goal:** feel the difference between ranked and exact matching.
- **Steps:** same corpus; query `"quick brown"` then `brown quick`.
- **Expected:** quoted form matches a.txt (score 1.0); the reversed *word*
  query still matches a.txt and b.txt — words ignore order, phrases don't.
- **Automated by:** `testPhraseSearch`.

## Play 3 — Case and punctuation immunity

- **Goal:** normalization you can rely on.
- **Steps:** query `QUICK!!! Fox...` then `"QUICK BROWN"`.
- **Expected:** identical results to `quick fox` / `"quick brown"` — tokens
  are lowercased and punctuation stripped on both index and query sides.
- **Automated by:** `testTokenizer`, `testPhraseSearch` (case-insensitivity).

## Play 4 — Empty and unknown queries

- **Goal:** degenerate input behaves predictably.
- **Steps:** query `zzz`, then `!!!`, then empty line, then `""`.
- **Expected:** `No results found.` every time — zero hits are a normal
  outcome, not an error ([spec-errors.md](spec-errors.md) §3).
- **Automated by:** `testTfidfRankingAndQueries` (edge queries).

## Play 5 — Deterministic ties

- **Goal:** same input ⇒ same output, every run.
- **Steps:** corpus with `b.txt` and `a.txt` containing identical text →
  query a shared word.
- **Expected:** equal scores; **a.txt listed before b.txt** (name-ascending
  tie-break).
- **Automated by:** `testDeterministicTieBreak`.

## Play 6 — Missing data dir

- **Goal:** the startup contract.
- **Steps:** `mv data data_tmp && ./search_engine` (or delete it).
- **Expected:** `No documents found in ./data/ - create the folder, add text
  files, and rerun.` on stderr, exit code 1, no prompt.
- **Automated by:** `run_tests.sh` (moves `data` away, asserts nonzero exit).

## Play 7 — The web endpoint

- **Goal:** same engine over HTTP.
- **Steps:**
  ```bash
  git clone --depth 1 --branch "v1.0+5" https://github.com/CrowCpp/Crow crow
  make web_server CROW_INCLUDE=-Icrow/include
  ./web_server &
  curl 'http://localhost:8080/search?q=quick+fox'
  curl -s -o /dev/null -w '%{http_code}\n' 'http://localhost:8080/search'
  ```
- **Expected:** HTML listing b.txt then a.txt; second curl prints **400**.
- **Automated by:** CI smoke step (identical assertions).

## Play 8 — Injection safety demo

- **Goal:** see the XSS defense working.
- **Steps:** `curl 'http://localhost:8080/search?q=<script>alert(1)</script>'`
- **Expected:** the query appears **escaped** in the heading
  (`&lt;script&gt;…`), rendered as text — no alert, no script tag.
- **Mechanics:** `escapeHtml()` on all dynamic text ([security.md](security.md) §4).

## Play 9 — Why deduplication matters (the fixed bug)

- **Goal:** understand the v1.1.0 fix by observation.
- **Steps:** corpus: `d1.txt = "the the the cat"`, `d2.txt = "the cat"` →
  query `the`.
- **Expected:** both docs match; `df(the) = 2` (not 4) — the ranking is
  stable and positive. (Pre-fix, `df` would have been inflated by repeats.)
- **Automated by:** `testIndexDedupesPostings`.

## Play 10 — Contributor onboarding path

- **Goal:** clone → green → first change.
- **Steps:**
  1. Plays 1–3. 2. `make test` green.
  3. Read [plan.md](plan.md) §2 + [decisions.md](decisions.md) (ADR-SE-3
     before touching scoring).
  4. Take a [roadmap.md](roadmap.md) item; engine changes need
     `test_engine.cpp` coverage in the same change ([commits.md](commits.md)).
- **Exit:** CI green on your branch ([spec-ci.md](spec-ci.md)).
