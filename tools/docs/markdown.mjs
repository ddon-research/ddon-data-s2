// Shared helpers for the docs checks: the Markdown files under docs/, their fences and the nav.
// Adapted from the reconstructor repository's tools/documentation/markdown.mjs.
import { existsSync, readdirSync, readFileSync } from "node:fs";
import { dirname, join, relative, resolve } from "node:path";
import { fileURLToPath } from "node:url";

export const toolDirectory = dirname(fileURLToPath(import.meta.url));
export const repositoryDirectory = resolve(toolDirectory, "../..");
export const dependencies = join(toolDirectory, "node_modules");

export function findMarkdownFiles(directory) {
  return readdirSync(directory, { withFileTypes: true }).flatMap((entry) => {
    const path = join(directory, entry.name);
    return entry.isDirectory() ? findMarkdownFiles(path) : path.endsWith(".md") ? [path] : [];
  }).sort();
}

export function markdownPaths() {
  return findMarkdownFiles(join(repositoryDirectory, "docs"));
}

// Track the enclosing fence so literal examples of Mermaid fences are not rendered.
// CommonMark fences may use backticks or tildes and longer closing delimiters.
export function extractFences(source, path = "Markdown") {
  const lines = source.split(/\r?\n/);
  const fences = [];
  let open;
  for (let index = 0; index < lines.length; index += 1) {
    const match = /^( {0,3})(`{3,}|~{3,})(.*)$/.exec(lines[index]);
    if (!match) continue;
    const delimiter = match[2];
    if (open) {
      if (delimiter[0] === open.character && delimiter.length >= open.length && !match[3].trim()) {
        fences.push({ language: open.language, content: lines.slice(open.start, index).join("\n"), line: open.start });
        open = undefined;
      }
    } else {
      if (delimiter[0] === "`" && match[3].includes("`")) continue;
      open = { character: delimiter[0], length: delimiter.length, language: match[3].trim().split(/\s+/)[0].toLowerCase(), start: index + 1 };
    }
  }
  if (open) throw new Error(`${path}:${open.start}: unclosed ${open.language || "code"} fence`);
  return fences;
}

// Every nav target in zensical.toml exists, and every page under docs/ is in the nav once:
// an orphan page builds without an error, so this script is the check.
export function checkNavigation() {
  const source = readFileSync(join(repositoryDirectory, "zensical.toml"), "utf8");
  const nav = [...source.matchAll(/=\s*"([^"]+\.md)"/g)].map((match) => match[1]);
  if (!nav.length) throw new Error("zensical.toml: the nav has no Markdown entries");
  const problems = [];
  const seen = new Set();
  for (const path of nav) {
    if (!existsSync(join(repositoryDirectory, "docs", path))) problems.push(`nav target missing: ${path}`);
    if (seen.has(path)) problems.push(`nav lists ${path} twice`);
    seen.add(path);
  }
  for (const file of markdownPaths()) {
    const page = relative(join(repositoryDirectory, "docs"), file).replaceAll("\\", "/");
    if (!seen.has(page)) problems.push(`page not in the nav: docs/${page}`);
  }
  return { pages: nav.length, problems };
}

export function relativeName(path) {
  return relative(repositoryDirectory, path).replaceAll("\\", "/");
}
