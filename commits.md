# Commits — Convention & History

Commit conventions plus the verified development history grounding
[changelog.md](changelog.md).

## 1. Convention

Conventional Commits style: `type: imperative summary` (lowercase, no
trailing period, ≤72 chars). Types: `feat`, `fix`, `test`, `ci`, `docs`,
`chore`, `build` (build-system changes use `build:`).

## 2. Remote-first workflow note

Changes land via the GitHub Contents API (file-by-file commits); each push
triggers CI. The gate is the **final commit of a batch** — intermediate red
runs during a multi-file push are expected. Same practice across this org's
repos.

## 3. Verified history (v1.0.0 → v1.1.0)

### v1.0.0 — initial implementation (2026-12-18)
Engine (with the duplicate-postings and negative-IDF defects), single-shot
CLI, Crow web server, placeholder-path CMakeLists + Makefile. No tests, no
CI.

### v1.1.0 — correctness, tests, CI (2026-12-18)
| Commit | Message | Evidence |
|---|---|---|
| (batch) | fix: dedupe postings, precompute TF, smooth IDF, real doc names, phrase search, robust utils; interactive CLI; escaped web output; testable Makefile | 14 files (`c2d80a1`…`16b34bd`) |
| (batch) | ci: add workflow - build, engine tests, CLI smoke, Crow web-server build + HTTP smoke | `4a83248` → **run [50312743489](https://github.com/Arvind826688/SearchEngineC--/actions/runs/50312743489): failure** — `asio.hpp` missing on runner |
| (batch) | ci: install asio and zlib headers for Crow web-server build | `7e1f775` → **run [50312933349](https://github.com/Arvind826688/SearchEngineC--/actions/runs/50312933349): success** — full pipeline green (build, tests, smoke, Crow build, HTTP smoke) |

### Documentation restoration (2026-12-19)
`docs:` batch adding the 22-file documentation system with README
cross-links. Gate: CI (build + tests + web smoke) must stay green after the
push.

## 4. Lessons encoded

1. **Diagnose from CI logs, not guesses** — the asio failure was identified
   from `--log-failed` and fixed with the exact distro packages; the fix
   commit names the cause.
2. **Correctness fixes need tests that encode the math** — the dedup and IDF
   fixes are pinned by `testIndexDedupesPostings` and the positive-score
   assertions in `testTfidfRankingAndQueries`; the worked example in
   [spec-engine.md](spec-engine.md) §6 reproduces the test numbers.
3. **External deps get pinned + smoked** — Crow's tag chain and the live HTTP
   smoke exist because header-only frameworks churn; the build recipe in the
   docs is the same one CI exercises.
4. **Remove dead build systems** — two build files with one real one invited
   drift; the CMakeLists was deleted rather than fixed ([decisions.md](decisions.md) ADR-SE-4).

## 5. Documentation commits

Docs land as `docs:` commits. Docs-only batches must not touch `include/`,
`src/`, `test_engine.cpp`, `run_tests.sh`, or the Makefile — CI (build +
tests + web smoke) is the no-regression guard on every docs push
([spec-ci.md](spec-ci.md)).
