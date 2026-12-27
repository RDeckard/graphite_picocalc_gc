# docs-site — plain-markdown source, three outputs

These Markdown pages form the user guide. Use relative page links,
tables and `$...$` or `$$...$$` math. Avoid extensions that require a
particular site generator.

## How the pipeline works

```
docs-site/SUMMARY.md   <- nav order + titles (the only source of truth)
docs-site/**/*.md      <- page content
        │
        ├── scripts/gen-doc-reference.py  → three generated reference pages
        ├── scripts/gen-wiki.sh           → build/wiki/*.md (gitignored, flat GitHub-wiki tree)
        └── scripts/gen-offline.sh        → build/offline/*.md(+.html/.pdf) (gitignored bundle)
```

`SUMMARY.md` is a plain nested markdown list of relative links (mdBook
style). The wiki and offline generators use it for page order and titles. It
is the only place page order is declared. Add a page by:

1. Creating the `.md` file under `docs-site/`.
2. Adding one link line to `SUMMARY.md` in the position you want it to
   appear.
3. Running `python3 scripts/validate_md.py docs-site/` to check it.

## Reference pages are generated — don't hand-edit

`docs-site/reference/function-catalog.md`, `key-reference.md`, and
`syntax-reference.md` carry a "do not edit by hand" header and are
regenerated from firmware source (`src/math/catalog.cpp`,
`src/apps/help_screen.cpp`) by `scripts/gen-doc-reference.py`. Firmware
stays the source of truth; these docs are derived from it, not written
independently. CI fails the build if the committed files differ from a
fresh run (see `.github/workflows/docs.yml`) — regenerate and commit
after any change to those source files.

## Wiki flattening rule

GitHub wikis are a flat namespace (no subdirectories). `gen-wiki.sh`
flattens `docs-site/**/*.md` with this deterministic rule:

- `index.md` → `Home.md` (GitHub's required landing-page name).
- Every other path has its directory separators and leading digits'
  separators turned into hyphens, and each path segment is Title-Cased
  word-by-word (splitting on `-`), e.g.:
  - `getting-started/build-and-flash.md` → `Getting-Started-Build-and-Flash.md`
  - `guide/01-basic-calculations.md` → `Guide-01-Basic-Calculations.md`
  - `reference/function-catalog.md` → `Reference-Function-Catalog.md`
- Relative markdown links between pages are rewritten to point at the
  flattened names, **with the `.md` suffix stripped** — GitHub wikis
  (Gollum) serve pages at extension-less URLs (`/wiki/Page-Name`), and a
  link ending in `.md` resolves to the raw file blob instead of the
  rendered page. The `.md` suffix is kept only on the filename written
  to disk, never on a link target.
- A `_Sidebar.md` is generated from `SUMMARY.md`'s structure, linking to
  the flattened (extension-less) names, so the wiki gets a persistent
  nav sidebar.

## Publishing to the wiki

Run `./scripts/gen-wiki.sh` from the repository root to preview the
flattened pages in `build/wiki/`. It writes local files only.

For a manual update, check out the **intended fork's wiki** separately,
copy in the generated pages, review the diff and publish only approved
changes. Check for pages maintained directly on the wiki before removing
any files.

The `publish-wiki` job in `.github/workflows/docs.yml` can synchronize
the repository's own wiki on pushes to `main` after the Markdown and
reference checks pass. Its steps are skipped without the `WIKI_TOKEN`
secret. Before enabling it, confirm the destination wiki is initialized
and dedicated to this output. The sync deletes pages outside the generated
tree. Keep any token with wiki write access in the repository's Actions
secrets.

## Offline bundle

`gen-offline.sh` always produces a single concatenated markdown file
(`build/offline/picocalc-gc-guide.md`, stdlib/shell only, no external
dependency — the guaranteed-available output). If `pandoc` is on `PATH`
it attempts to produce a self-contained HTML file and a PDF. Check the
output files, since PDF generation also needs a LaTeX engine. If pandoc is missing, the script prints
`brew install pandoc` and exits 0 (not a failure — the markdown bundle
alone is still useful).

## Validating

```bash
python3 scripts/validate_md.py docs-site/
```

Checks: balanced `$...$` math delimiters, no bare Unicode math glyphs
outside math mode (write `$\pi$` or `` `pi` ``, never a bare `π`),
balanced code fences, well-formed links, consistent markdown-table
column counts. CI runs this over `docs-site/ docs/ AGENTS.md README.md`
on every push/PR.
