#!/usr/bin/env bash
# The client docs' check: navigation, every Mermaid diagram through mermaid-cli, every draw.io pair
# (validate_drawio.py, a port of the reconstructor's xtask diagram check, so neither the
# reconstructor nor draw.io is needed), no project-internal mention in the pages
# (validate_internals.py), the source links (source_links.py: its cases, then every link to a
# source file and every line it names), the hover abbreviations (abbreviations.py: its cases, then
# includes/abbreviations.md against the glossary it is generated from), the export totals
# (export_totals.py: its cases, then includes/export-totals.md against recompilation/export.json),
# then the strict, clean
# Zensical build, run through source_links.py, which turns those links into GitHub addresses at
# the commit built.
#
# Run from anywhere:
#   bash tools/docs/check.sh           every check and the build: what a docs change and a merge run
#   bash tools/docs/check.sh --quick   every check before the build (about 10 s once the tools
#                                      are installed): what a docs agent runs before it hands over
#   bash tools/docs/check.sh --build   the strict build alone: what the Pages workflow publishes
#
# Each step prints its wall time and runs under a bound that names it when it hangs
# (DOCS_STEP_TIMEOUT, in seconds, overrides every bound). The npm tools and the Python
# environment live once per lockfile under DOCS_CACHE_DIR (default: docs-cache in the
# repository's common git directory, which every worktree shares, on the worktrees' drive),
# and so do uv's cache, the privacy plugin's downloads and the diagrams that rendered, so a fresh
# worktree installs and downloads nothing and renders only the diagrams it changed. Zensical
# builds no subset of pages (its build takes no page list, and a page left out breaks every
# strict link to it), so the build is always whole; it takes about 30 s.
set -euo pipefail
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
root="$(cd "$here/../.." && pwd)"

mode=all
case "${1:-}" in
  "") ;;
  --build) mode=build ;;
  --quick) mode=quick ;;
  *) echo "usage: bash tools/docs/check.sh [--quick | --build]" >&2; exit 2 ;;
esac
needed=(uv git)
[ "$mode" != build ] && needed+=(node npm)
for tool in "${needed[@]}"; do
  command -v "$tool" >/dev/null || { echo "check.sh: $tool not found on PATH" >&2; exit 1; }
done

# ---- The bounded, timed step -----------------------------------------------------------------

# Stop a step's whole process tree, child by child from ps; on Windows each one also through
# taskkill, whose /T reaches the native children of uv and node that Git Bash's ps and kill miss.
stop_tree() {
  local children child
  children="$(ps -ef | awk -v parent="$1" '$3 == parent { print $2 }')"
  if [ -r "/proc/$1/winpid" ]; then
    taskkill //F //T //PID "$(cat "/proc/$1/winpid")" >/dev/null 2>&1 || true
  fi
  kill -KILL "$1" 2>/dev/null || true
  for child in $children; do stop_tree "$child"; done
}

# step NAME BOUND_SECONDS COMMAND...: run COMMAND, print its wall time, and stop it, naming the
# step, when it runs past its bound (exit 124).
step() {
  local name=$1 bound=${DOCS_STEP_TIMEOUT:-$2} start=$SECONDS pid watchdog rc=0 fired
  shift 2
  fired="$(mktemp)"
  rm -f "$fired"
  "$@" &
  pid=$!
  (
    end=$((SECONDS + bound))
    while kill -0 "$pid" 2>/dev/null; do
      if [ "$SECONDS" -ge "$end" ]; then
        echo "check.sh: step '$name' ran past its bound of ${bound} s; stopping it" >&2
        : >"$fired"
        stop_tree "$pid"
        exit 0
      fi
      sleep 1
    done
  ) &
  watchdog=$!
  wait "$pid" || rc=$?
  wait "$watchdog" 2>/dev/null || true
  if [ -e "$fired" ]; then
    rm -f "$fired"
    echo "check.sh: $name: timed out after $((SECONDS - start)) s" >&2
    exit 124
  fi
  if [ "$rc" -ne 0 ]; then
    echo "check.sh: $name: failed (exit $rc) after $((SECONDS - start)) s" >&2
    exit "$rc"
  fi
  echo "check.sh: $name: ok in $((SECONDS - start)) s"
}

# ---- The shared caches -----------------------------------------------------------------------

cache_root="${DOCS_CACHE_DIR:-$(git -C "$root" rev-parse --path-format=absolute --git-common-dir)/docs-cache}"
mkdir -p "$cache_root"
lock_key() { cat "$@" | sha256sum | cut -c1-16; }

# uv's cache on the worktrees' drive lets uv hardlink instead of copying (a cache on C: and a
# worktree on D: copied every package, 1 min 48 s), and one environment per lockfile serves every
# worktree. A caller's own UV_CACHE_DIR (the Pages workflow's setup-uv) is kept.
export UV_CACHE_DIR="${UV_CACHE_DIR:-$cache_root/uv}"
export UV_PROJECT_ENVIRONMENT="$cache_root/venv-$(lock_key "$here/pyproject.toml" "$here/uv.lock")"
python_env() {
  uv sync --project "$here" --locked --quiet
}

# The npm tools, installed once per lockfile into a directory of their own and moved into place
# whole, so two checks starting together never see half an install.
node_dir="$cache_root/node-$(lock_key "$here/package.json" "$here/package-lock.json")"
node_tools() {
  local tmp
  [ -d "$node_dir/node_modules/@mermaid-js/mermaid-cli" ] && return 0
  tmp="$(mktemp -d "$cache_root/node-install.XXXXXX")"
  cp "$here/package.json" "$here/package-lock.json" "$tmp/"
  npm ci --prefix "$tmp" --no-audit --no-fund --loglevel=error
  mv "$tmp" "$node_dir" 2>/dev/null || { rm -rf "$tmp"; [ -d "$node_dir/node_modules/@mermaid-js/mermaid-cli" ]; }
}

# The privacy plugin's downloads (zensical.toml's cache_dir): a fresh worktree starts from the
# shared copy, and each file it fetched joins the shared copy through a rename, so a reader never
# sees half a file.
privacy_dir="$here/.cache/privacy"
shared_privacy="$cache_root/privacy"
privacy_seed() {
  if [ -d "$shared_privacy" ] && [ ! -d "$privacy_dir" ]; then
    mkdir -p "$here/.cache"
    cp -r "$shared_privacy" "$privacy_dir"
  fi
}
privacy_keep() {
  local file
  [ -d "$privacy_dir" ] || return 0
  (cd "$privacy_dir" && find . -type f) | while IFS= read -r file; do
    [ -e "$shared_privacy/$file" ] && continue
    mkdir -p "$(dirname "$shared_privacy/$file")"
    cp "$privacy_dir/$file" "$shared_privacy/$file.$$" && mv -f "$shared_privacy/$file.$$" "$shared_privacy/$file"
  done
}

# ---- The checks ------------------------------------------------------------------------------

zensical_build() {
  cd "$root"
  privacy_seed
  # Through the source links' module: it stamps the links' inputs that zensical.toml watches,
  # and puts the root on the import path, where zensical.toml finds the module.
  uv run --project "$here" --no-sync python -m tools.docs.source_links build --strict --clean -f zensical.toml
  privacy_keep
  # The theme's features must reach the built page: a TOML table in their place is silently
  # reduced to its keys, which drops every feature without an error.
  grep -q '"features":\["navigation.sections"' "$here/site/index.html" || {
    echo "check.sh: the built site lost zensical.toml's theme features (keep them a list)" >&2
    return 1
  }
}

# The export totals' cases, and the Home and About pages' paragraph against the export's record.
export_totals() {
  cd "$root"
  uv run --project "$here" --no-sync python -m unittest -q tools.docs.test_export_totals
  uv run --project "$here" --no-sync python -m tools.docs.export_totals --check
}

# The source links' cases and check, from the root, where their module is imported.
source_links() {
  cd "$root"
  uv run --project "$here" --no-sync python -m unittest -q tools.docs.test_source_links
  uv run --project "$here" --no-sync python -m tools.docs.source_links check
}

# The hover abbreviations' cases, and the file the build's abbr reads against its glossary.
abbreviations() {
  cd "$root"
  uv run --project "$here" --no-sync python -m unittest -q tools.docs.test_abbreviations
  uv run --project "$here" --no-sync python -m tools.docs.abbreviations --check
}

step "python environment" 600 python_env
if [ "$mode" != build ]; then
  step "npm tools" 600 node_tools
  export DOCS_NODE_MODULES="$node_dir/node_modules"
  export DOCS_MERMAID_CACHE="$cache_root/mermaid-rendered"
  step "navigation" 60 node "$here/validate-nav.mjs"
  step "mermaid" 600 node "$here/validate-mermaid.mjs"
  step "draw.io" 120 uv run --project "$here" --no-sync python "$here/validate_drawio.py"
  step "internals" 120 uv run --project "$here" --no-sync python "$here/validate_internals.py"
  step "source links" 120 source_links
  step "abbreviations" 60 abbreviations
  step "export totals" 60 export_totals
fi
[ "$mode" = quick ] && exit 0
step "zensical build" 600 zensical_build
