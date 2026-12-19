# Spec — Visual (spec-visual)

Presentation standards: CLI/web output, docs diagrams, badges, and naming.

## 1. CLI output contract

| Rule | Detail |
|---|---|
| Plain ASCII | no colors, no ANSI escapes — CI-greppable |
| Lowercase labels | `Indexed N document(s) from ./data/`, `search> `, `N result(s):`, `No results found.` |
| Two-space indent | result lines (`  ./data/b.txt | score: 0.346574`) |
| Pipe separator | `name | score: value` — stable field order |
| Prompt | `search> ` with `std::flush`, no newline |
| Errors | stderr, one line, lowercase start, no trailing period |
| Exit codes | 0 = clean quit; 1 = startup failure (missing data dir) |

The smoke tests and CI assert substrings of this contract; wording is
interface ([spec-errors.md](spec-errors.md) §7).

## 2. Web output contract

- Minimal HTML: `<html><body><h1>Search Results for "{escaped query}"</h1>`
  + `<ul>` of `<li>{escaped name} (Score: {score})</li>`.
- All dynamic text HTML-escaped (`& < > " '`).
- No CSS/JS by design ([spec-ux.md](spec-ux.md) §3) — the page is a data view.
- 400 body is plain text naming the missing parameter.

## 3. Documentation diagrams

- `flowchart LR` for architecture (data → utils → engine; two front ends);
  `flowchart TD` for the search decision flow ([spec-engine.md](spec-engine.md) §4).
- Short node ids (`Data`, `Utils`, `Engine`, `CLI`, `Web`); solid arrows for
  data flow.
- Tables over prose for scoring rules, build variables, and error cases.

## 4. Naming conventions

| Kind | Convention | Examples |
|---|---|---|
| Files/sources | snake_case | `search_engine.cpp`, `run_tests.sh` |
| Targets | binary names | `search_engine`, `web_server`, `test_engine` |
| Types | PascalCase | `SearchEngine`, `Indexer`, `Utils` |
| Functions | camelCase | `indexDocuments`, `createInvertedIndex`, `calculateTF` |
| Members | snake_case with trailing-underscore-free privates | `documentNames`, `idfScores` |
| Test groups | `testXxx` functions | `testTokenizer`, `testPhraseSearch` |
| Docs files | kebab-case | `spec-engine.md`, `play-listing.md` |

## 5. Numbers in output

- Scores print via default `ostream` double formatting — 6 significant
  digits, no fixed precision. Ordering (the actual contract) is stable;
  exact digits are not ([spec-ux.md](spec-ux.md) §2).
- Document counts, result counts: integers, no locale grouping.

## 6. Badges (README header)

| Badge | Source |
|---|---|
| CI workflow | GitHub Actions badge (branch=main) |
| C++ standard | static `C++17` shield |
| License | MIT shield |

## 7. Documentation voice

- Present tense, direct ("The tokenizer strips…"); the engine's math shown
  in fenced code or inline `ln(1 + N/(1+df))` form, never images.
- Statuses exactly: **Implemented**, **Planned**, **Proposed**, **Out of
  scope** — matching [plan.md](plan.md) and [decisions.md](decisions.md).
- Worked examples use the same 3-document corpus as the unit tests so readers
  can verify by running `make test` ([spec-engine.md](spec-engine.md) §6).
