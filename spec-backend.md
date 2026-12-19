# Spec — Backend Services & Interfaces (spec-backend)

The two front ends over one engine, plus the build system that assembles
them.

## 1. Process & target map

| Target | Sources | Links | Depends on |
|---|---|---|---|
| `search_engine` (CLI) | `main.cpp`, `search_engine.cpp`, `indexer.cpp`, `utils.cpp` | pthreads | nothing external |
| `web_server` | `web_server.cpp`, + same engine sources | pthreads | Crow headers (`CROW_INCLUDE`), Asio, zlib |
| `test_engine` (via `make test`/`run_tests.sh`) | `test_engine.cpp`, + engine sources | — | nothing external |

One engine, two front ends — neither front end duplicates scoring logic.

## 2. CLI surface (`src/main.cpp`)

```
chat… no — search_engine [no args]
```

| Behavior | Detail |
|---|---|
| Startup | loads `./data/` (regular files, sorted); error + exit 1 if none |
| Banner | "Indexed N document(s)…", query hint, `:quit` instructions |
| Prompt | `search> ` per iteration |
| Quit | `:quit`, `:q`, `quit`, `exit`, or EOF (Ctrl-D) |
| Empty input | re-prompt (no error) |
| Output | `K result(s):` then `  <name> | score: <s>` per hit, or `No results found.` |
| Exit code | 0 on clean quit; 1 on missing data dir |

Blanket `catch (std::exception&)` in main would mask bugs — instead, the
loading path is the only throwing path and is handled explicitly; queries
cannot throw (engine returns empty vectors for degenerate input).

## 3. Web surface (`src/web_server.cpp`)

| Aspect | Value |
|---|---|
| Framework | Crow (`SimpleApp`), multithreaded |
| Bind | `0.0.0.0:8080` |
| Route | `GET /search?q=<query>` |
| Missing `q` | HTTP 400 "Query parameter 'q' is required" |
| Success | HTML page: heading with escaped query, `<ul>` of `<li>{escaped doc} (Score: {score})</li>` |
| No data dir | console error + exit 1 (server refuses to start empty) |
| Startup order | index built **before** `app.run()` — queries never hit a half-built index |

Crow's request handling is multi-threaded; `SearchEngine::search` is
**read-only after indexing** (all structures immutable post-build), so
concurrent queries are safe without locks ([decisions.md](decisions.md)
ADR-SE-1). Headers: [spec-engine.md](spec-engine.md) §4.

## 4. Build system (Makefile)

| Variable | Default | Purpose |
|---|---|---|
| `CXX` | `g++` | compiler (overridable: clang++) |
| `CXXFLAGS` | `-std=c++17 -Wall -Wextra -O2` | strictness + optimization |
| `CROW_INCLUDE` | `-I$(HOME)/.local/include` | Crow headers for `web_server` only |
| `INCLUDE` | `-Iinclude $(CROW_INCLUDE)` | applied to all compiles |

Targets: `all` (both binaries), `search_engine`, `web_server`, `test` (runs
`run_tests.sh`), `clean` (objects, deps, binaries, `test_engine`, generated
`data/`). Dependency tracking via `-MMD -MP` + `-include *.d` — header edits
trigger correct rebuilds.

**Why Makefile, not CMake:** the project is a flat two-binary build; a
hand-written Makefile stays readable and needs no generator. The removed
CMakeLists (v1.0 era) referenced a non-existent placeholder path — the
Makefile's `CROW_INCLUDE` override is the honest equivalent
([decisions.md](decisions.md) ADR-SE-4).

## 5. Library surface (`include/*.h`)

```cpp
SearchEngine engine;
engine.indexDocuments(docs);                    // generated names
engine.indexDocuments(names, docs);             // real names
auto results = engine.search(query);            // vector<pair<name, score>>
```

`Indexer` is public too (`tokenize`, `createInvertedIndex`) — the engine uses
it and tests exercise it directly. `Utils::readFile` /
`Utils::getFilesInDirectory` are the safe I/O helpers ([security.md](security.md) §3).

## 6. Integration points (documented, not shipped)

- Embedding: link the four engine sources into any C++17 target and call the
  library surface — no globals, no singletons.
- Alternative front ends (REPL over stdin already; a TUI or HTTP JSON API
  would be new front ends over the same seam) — within scope only as
  presentation, per [plan.md](plan.md) §2.
