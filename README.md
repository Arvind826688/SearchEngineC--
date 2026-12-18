# SearchEngineC++

A C++17 inverted-index and TF-IDF ranked search engine with both an
interactive CLI (`src/main.cpp`) and a Crow HTTP web interface
(`src/web_server.cpp`).

**Status:** Available — fixed, tested (6 engine test groups + CLI smoke tests),
and continuously verified by CI (build + tests + web-server smoke on every
push). Licensed under MIT.

## Key Capabilities

- **Inverted Index & TF-IDF Ranking** (`include/search_engine.h`,
  `src/search_engine.cpp`, `src/indexer.cpp`): indexes documents and ranks
  query results with TF-IDF scores (smooth IDF `ln(1 + N/(1+df))`, scores are
  always positive). Posting lists are deduplicated and sorted; per-document
  term frequencies are precomputed at index time, so queries are fast.
- **Phrase search**: wrap a query in double quotes (`"quick brown"`) for
  exact, case-insensitive phrase matching.
- **CLI**: interactive loop over `./data/` documents with real file names,
  `:quit` to exit, and a helpful error when the data folder is missing.
- **Web interface**: multithreaded Crow HTTP endpoint `GET /search?q=...` on
  port `8080` with HTML-escaped output.

## Architecture

```mermaid
flowchart LR
    Data["./data/ Documents"] --> Utils["Utils (utils.cpp)"]
    Utils --> Engine["SearchEngine (Inverted Index + TF-IDF)"]
    CLI["CLI (src/main.cpp)"] --> Engine
    Web["Crow HTTP Server :8080 (src/web_server.cpp)"] --> Engine
```

## Quick Start

### Prerequisites
- `g++` with C++17 support, `make`
- Crow headers for the `web_server` target (see below)

### Build & Run the CLI
```bash
make search_engine
mkdir -p data          # put .txt documents here
./search_engine
```

### Build & Run the Web Server
```bash
git clone --depth 1 --branch "v1.0+5" https://github.com/CrowCpp/Crow crow
make web_server CROW_INCLUDE=-Icrow/include
./web_server           # then open http://localhost:8080/search?q=your+query
```

## Testing

```bash
make test              # builds & runs engine unit tests + CLI smoke tests
```

CI builds the CLI, runs the full test suite, additionally compiles the Crow
web server against a pinned Crow checkout, and smoke-tests `GET /search?q=`.

## Tech Stack
- C++17, `Makefile`, Crow HTTP microframework, POSIX threads.

## License
MIT — see [LICENSE](LICENSE).
