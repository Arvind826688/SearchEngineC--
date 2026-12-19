# Spec — UX (spec-ux)

User experience for the CLI and the web endpoint: flows, output contracts,
and feedback behavior.

## 1. Audiences

| Persona | Surface | Need |
|---|---|---|
| Learner (primary) | CLI | see ranked retrieval work on their own files, immediately |
| Tinkerer | web server | query from a browser/curl; wire it into something else |
| Contributor | both | predictable output to assert against |

## 2. CLI experience

### Session flow
```
$ ./search_engine
Indexed 3 document(s) from ./data/
Type a search query (wrap it in "quotes" for phrase search), or :quit to exit.

search> quick fox
2 result(s):
  ./data/b.txt | score: 0.346574
  ./data/a.txt | score: 0.154307

search> "quick brown"
1 result(s):
  ./data/a.txt | score: 1

search> zzz
No results found.

search> :quit
Bye!
```

### Interaction rules
| Situation | Behavior |
|---|---|
| Startup with no `./data/` | one-line error to stderr, exit 1 (before any prompt) |
| Empty input line | silently re-prompt |
| Unknown words | "No results found." (never an error) |
| Phrase with zero hits | "No results found." |
| Quit words / Ctrl-D | `Bye!` + exit 0 |
| Punctuation-only query | tokenizes to nothing → "No results found." (documented) |

Output style: plain ASCII, no colors, no paging — script-friendly and
CI-greppable. Scores are printed with default `double` formatting (6
significant digits) — exact digits are not an interface guarantee; ordering
is.

Document names print as the path the CLI loaded (`./data/b.txt`) — the real
name, not a fabricated id ([changelog.md](changelog.md) v1.1.0 "Fixed").

## 3. Web experience

`GET /search?q=...` returns a minimal HTML page:

```html
<html><body><h1>Search Results for "quick fox"</h1>
<ul>
<li>./data/b.txt (Score: 0.346574)</li>
<li>./data/a.txt (Score: 0.154307)</li>
</ul>
</body></html>
```

| Rule | Detail |
|---|---|
| Escaping | query and doc names pass through `escapeHtml` (`& < > " '`) — the query is *content*, never markup ([security.md](security.md) §4) |
| Missing `q` | 400 with a plain-text hint naming the parameter |
| Empty `q=` | treated as an empty query → "No results found" body (200) |
| Ordering | identical to CLI (same engine) |

Intentionally spartan: no CSS/JS/framework — the endpoint is a demo of the
engine and a curl target, not a product UI (roadmap's snippet/limit work is
the only presentation upgrade planned; [roadmap.md](roadmap.md) §3).

## 4. Feedback principles (both surfaces)

1. **Never fail silently on empty results** — say "No results found" /
   render an empty list; zero-hit queries are a normal outcome, not an error.
2. **Exit codes mean it** — 0 = ran and quit; 1 = couldn't start (data dir).
   Scripts can rely on this (the CI smoke test does).
3. **The query is echoed** — heading in web, visible in prompt flow; users
   can confirm what was actually searched (tokenized form may differ).
4. **Scores are informative, not absolute** — shown raw; their meaning is
   documented ([spec-engine.md](spec-engine.md) §3) rather than masquerading
   as percentages.

## 5. UX anti-goals (scope)

No colored output, no pager integration, no query history, no autocomplete,
no JSON API (a JSON variant of the web route would be a new front end —
proposable, not promised; [plan.md](plan.md) §2). The CLI is a teaching
interface for the engine, and stays one.
