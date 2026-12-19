# Spec — i18n (spec-i18n)

Internationalization, encoding, and localization posture.

## 1. Current state (and why)

- **UI language:** English only (CLI banners, prompts, web page headings).
- **Tokenization is ASCII-oriented:** `std::isalnum`/`std::tolower` on bytes.
  This is the single most consequential encoding decision in the project:

| Input | Behavior today |
|---|---|
| ASCII English | correct |
| Accented words (`café`) | tokenizes as `caf` + opaque bytes — matches only byte-identical queries |
| CJK text | each multibyte char is a non-alnum byte run → dropped unless adjacent to ASCII |
| UTF-8 bytes in queries | byte-safe (no UB — `tolower` is fed `unsigned char`), linguistically wrong |

- **Why not fixed in v1.1.0:** a correct fix (UTF-8 decoding + Unicode case
  folding) is a real chunk of work or a dependency decision — tracked as the
  top roadmap item ([roadmap.md](roadmap.md) §1, decision factors in
  [decisions.md](decisions.md) ADR-SE-3). Shipping it half-done (e.g. only
  Latin-1) would be worse than documenting the boundary.

## 2. What is already locale-safe

| Aspect | State |
|---|---|
| File reading | binary mode — bytes preserved exactly |
| Phrase search | byte-wise case-folded substring on the lowered copy — consistent with the tokenizer's level of Unicode awareness |
| Sorting results | byte-wise `std::string` comparison — deterministic across locales (no `LC_COLLATE` dependency) |
| Scores | pure doubles — no locale formatting in the engine; the CLI/web print with default formatting (dot decimal) |
| No locale API calls | no `setlocale`, no `std::locale` anywhere — behavior cannot drift with the host environment |

Deliberate: **the engine is locale-independent by construction** — the same
input produces the same output on any machine. The cost is the ASCII
tokenization boundary above.

## 3. Boundaries (documented, accepted)

- English-only UI strings ([spec-ux.md](spec-ux.md)); extraction to gettext
  would follow the org-wide pattern if ever needed — not planned.
- No Unicode normalization (NFC/NFD): even with UTF-8 tokenization, `café` in
  NFC and NFD would remain different terms unless normalization is added
  alongside (both are part of roadmap item #1's scope note).
- Document names are printed as loaded — byte-transparent.

## 4. Rules for contributors

1. Feed `std::isalnum`/`tolower` **unsigned char** (already the pattern —
   prevents UB on negative chars).
2. Do not add locale-dependent formatting (`printf %lld` with locale,imbue…)
   — keep output ASCII-stable so CI greps keep working.
3. Any tokenization change must update `testTokenizer` and the ranking tests
   together ([commits.md](commits.md) §4).
4. If you touch phrase search, remember the lowercase copy is the corpus —
   keep it in sync with the tokenizer's case rules.

## 5. Revisit triggers

Open an ADR before changing if: a non-ASCII corpus becomes a primary use
case; someone needs CJK/Arabic indexing; or the web front end grows UI strings
in another language. The planned shape: decode → fold → tokenize pipeline in
`Indexer`, with the ASCII path kept as a fast path ([roadmap.md](roadmap.md) §1).
