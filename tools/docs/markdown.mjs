// Shared helpers for the docs checks: the Markdown files under docs/, their fences and the nav.
// Adapted from the reconstructor repository's tools/documentation/markdown.mjs.
import { existsSync, readdirSync, readFileSync } from "node:fs";
import { basename, dirname, join, relative, resolve } from "node:path";
import { fileURLToPath } from "node:url";

export const toolDirectory = dirname(fileURLToPath(import.meta.url));
export const repositoryDirectory = resolve(toolDirectory, "../..");
// check.sh points DOCS_NODE_MODULES at the tools it installs once per lockfile for every worktree.
export const dependencies = process.env.DOCS_NODE_MODULES || join(toolDirectory, "node_modules");

export function findMarkdownFiles(directory) {
  return readdirSync(directory, { withFileTypes: true }).flatMap((entry) => {
    const path = join(directory, entry.name);
    return entry.isDirectory() ? findMarkdownFiles(path) : path.endsWith(".md") ? [path] : [];
  }).sort();
}

// A page whose name starts with "_" is a source for writers (the class-page template), which
// zensical.toml's exclude_docs keeps out of the build.
export function isExcluded(file) {
  return basename(file).startsWith("_");
}

export function markdownPaths() {
  return findMarkdownFiles(join(repositoryDirectory, "docs")).filter((file) => !isExcluded(file));
}

// Track the enclosing fence so literal examples of Mermaid fences are not rendered.
// CommonMark fences may use backticks or tildes and longer closing delimiters. A fence inside
// an admonition or a content tab is indented by its container: the fence's own indentation is
// stripped from its lines, so those diagrams are checked too.
export function extractFences(source, path = "Markdown") {
  const lines = source.split(/\r?\n/);
  const fences = [];
  let open;
  for (let index = 0; index < lines.length; index += 1) {
    const match = /^( *)(`{3,}|~{3,})(.*)$/.exec(lines[index]);
    if (!match) continue;
    const delimiter = match[2];
    if (open) {
      if (delimiter[0] === open.character && delimiter.length >= open.length && !match[3].trim()) {
        const body = lines.slice(open.start, index).map((line) => stripIndent(line, open.indent));
        fences.push({ language: open.language, content: body.join("\n"), line: open.start });
        open = undefined;
      }
    } else {
      if (delimiter[0] === "`" && match[3].includes("`")) continue;
      open = { character: delimiter[0], length: delimiter.length, indent: match[1].length, language: match[3].trim().split(/\s+/)[0].toLowerCase(), start: index + 1 };
    }
  }
  if (open) throw new Error(`${path}:${open.start}: unclosed ${open.language || "code"} fence`);
  return fences;
}

function stripIndent(line, indent) {
  const leading = /^ */.exec(line)[0].length;
  return line.slice(Math.min(leading, indent));
}

// Class pages sit under reference/resource-classes/<category>/ and reference/data-classes/<category>/
// and are reached from their category's index page, which the nav lists; the nav does not list
// each class (one rule for both class trees).
const classPage = /^reference\/(?:resource|data)-classes\/[^/]+\/(?!index\.md$)[^/]+\.md$/;

function linkedFromIndex(page) {
  const index = join(repositoryDirectory, "docs", dirname(page), "index.md");
  if (!existsSync(index)) return false;
  const name = page.split("/").pop();
  return readFileSync(index, "utf8").includes(`](${name})`);
}

// Every nav target in zensical.toml exists, and every page under docs/ is in the nav once, or,
// for a class page, linked from its category index: an orphan page builds without an error, so
// this script is the check.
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
    if (seen.has(page)) continue;
    if (classPage.test(page)) {
      if (!linkedFromIndex(page)) problems.push(`class page not linked from its category index: docs/${page}`);
    } else {
      problems.push(`page not in the nav: docs/${page}`);
    }
  }
  return { pages: nav.length, problems };
}

export function relativeName(path) {
  return relative(repositoryDirectory, path).replaceAll("\\", "/");
}
