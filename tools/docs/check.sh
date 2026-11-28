#!/usr/bin/env bash
# The client docs' check: navigation, every Mermaid diagram through mmdc, every draw.io pair
# (validate_drawio.py, a port of the reconstructor's xtask diagram check, so neither the
# reconstructor nor draw.io is needed), no project-internal mention in the pages
# (validate_internals.py), then the strict, clean Zensical build.
# Run from anywhere: bash tools/docs/check.sh
# First run (or after a lockfile change): npm ci --prefix tools/docs
set -euo pipefail
for tool in node npm uv; do
  command -v "$tool" >/dev/null || { echo "check.sh: $tool not found on PATH" >&2; exit 1; }
done
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
root="$(cd "$here/../.." && pwd)"
[ -d "$here/node_modules/@mermaid-js/mermaid-cli" ] || npm ci --prefix "$here" --no-audit --no-fund
node "$here/validate-nav.mjs"
node "$here/validate-mermaid.mjs"
uv run --project "$here" --locked python "$here/validate_drawio.py"
uv run --project "$here" --locked python "$here/validate_internals.py"
cd "$root"
uv run --project "$here" --locked zensical build --strict --clean -f zensical.toml
# The theme's features must reach the built page: a TOML table in their place is silently
# reduced to its keys, which drops every feature without an error.
grep -q '"features":\["navigation.sections"' "$here/site/index.html" || {
  echo "check.sh: the built site lost zensical.toml's theme features (keep them a list)" >&2
  exit 1
}
