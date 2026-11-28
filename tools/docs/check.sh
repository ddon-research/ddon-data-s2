#!/usr/bin/env bash
# The client docs' check: navigation, every Mermaid diagram through mmdc, then the strict, clean
# Zensical build. Run from anywhere: bash tools/docs/check.sh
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
cd "$root"
uv run --project "$here" --locked zensical build --strict --clean -f zensical.toml
