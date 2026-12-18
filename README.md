# SearchEngineC++

A C++17 inverted-index and TF-IDF ranked search engine with both a CLI (`src/main.cpp`) and a Crow HTTP web interface (`src/web_server.cpp`).

**Status:** Available (local Makefile build for CLI and Crow web server)

## Key Capabilities

- **Inverted Index & TF-IDF Ranking** (`include/search_engine.h`, `src/search_engine.cpp`, `src/indexer.cpp`): Indexes documents from `./data/` and ranks query results using TF-IDF scores.
- **CLI & Web Interfaces**: Interactive CLI (`search_engine`) and multithreaded Crow HTTP endpoint `GET /search?q=...` on port `8080` (`web_server`).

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
- `g++` with C++17 support, `make`, `pthread`
- Crow headers (`crow_all.h`) for the `web_server` target (update `INCLUDE` in `Makefile`)

### Build & Run
```bash
make search_engine
./search_engine
```

## Tech Stack
- C++17, `Makefile`, Crow HTTP microframework.

## License
No license file is currently present in this repository.