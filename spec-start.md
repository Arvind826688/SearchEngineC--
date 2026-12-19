# Spec — Getting Started (spec-start)

Zero to a ranked search over your own documents, then zero to contributing.

## 1. Prerequisites

| Requirement | Version | Notes |
|---|---|---|
| g++ | C++17-capable (GCC 8+) | also Clang; CI uses Ubuntu's g++ |
| make | any | Makefile-based build |
| Crow headers | v1.0+ tag | **only** for the `web_server` target |
| libasio / zlib | system packages | Crow's own requirements (CI installs `libasio-dev zlib1g-dev`) |
| pthreads | present on Linux/macOS | linked by the Makefile |

The CLI (`search_engine`) has **no external dependencies**.

## 2. Build & run the CLI (60 seconds)

```bash
git clone https://github.com/Arvind826688/SearchEngineC--.git
cd SearchEngineC--
make search_engine
mkdir -p data                 # put any .txt files here
./search_engine
```

Interactive session:

```
Indexed 3 document(s) from ./data/
Type a search query (wrap it in "quotes" for phrase search), or :quit to exit.

search> fox
2 result(s):
  ./data/b.txt | score: 0.255413
  ./data/a.txt | score: 0.113517

search> "QUICK BROWN"
1 result(s):
  ./data/a.txt | score: 1

search> :quit
Bye!
```

- Word queries → TF-IDF ranked results (higher score = more relevant).
- Quoted queries → exact case-insensitive phrase matches (score 1.0).
- `:quit`, `:q`, `quit`, or `exit` leaves the loop; Ctrl-D works too.
- Missing/empty `./data/` → clear error, exit code 1.

## 3. Build & run the web server

```bash
git clone --depth 1 --branch "v1.0+5" https://github.com/CrowCpp/Crow crow
make web_server CROW_INCLUDE=-Icrow/include
mkdir -p data && printf 'hello world' > data/hello.txt
./web_server
```

Then: `curl 'http://localhost:8080/search?q=hello'` → HTML list of matches.
Omitting `?q=` → HTTP 400. Server binds `0.0.0.0:8080` and is multithreaded
([security.md](security.md) §3 covers the exposure implications).

## 4. Run the tests

```bash
make test        # or: bash run_tests.sh after building
```

What runs:
1. **Engine unit tests** (`test_engine.cpp`, 6 groups) — tokenizer, index
   dedup, TF-IDF ranking & edge queries, phrase search, name overload,
   deterministic tie-break.
2. **CLI smoke tests** — boots the CLI against a generated `data/` dir,
   asserts ranked delivery, phrase filtering, and the missing-dir exit code.

The identical steps run in CI ([spec-ci.md](spec-ci.md)) plus the Crow build
and a live HTTP smoke.

## 5. Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| `asio.hpp: No such file` | Crow needs standalone Asio headers | `sudo apt-get install libasio-dev zlib1g-dev` (what CI does) |
| `crow.h: No such file` | `CROW_INCLUDE` not pointing at Crow | clone Crow and pass `-Icrow/include` |
| `No documents found in ./data/` | dir missing/empty | create it and add text files, then rerun |
| Scores seem small/negative-free but tiny | normal: smoothed IDF ranges ~0–ln(1+N); see [spec-engine.md](spec-engine.md) §3 |
| Query for punctuation (`!!!`) returns nothing | by design — punctuation-only tokens are dropped | search for words |
| Port 8080 busy | another web_server running | stop it or change `app.port(8080)` in `src/web_server.cpp` |

## 6. Contributor quick-path

1. Read [plan.md](plan.md) §2 (scope) and [decisions.md](decisions.md).
2. `make test` green before and after your change.
3. Follow [commits.md](commits.md); engine-level changes need a matching
   test in `test_engine.cpp`.
4. Architectural proposals (e.g. BM25 — see ADR-SE-3) go through
   [decisions.md](decisions.md) first.
