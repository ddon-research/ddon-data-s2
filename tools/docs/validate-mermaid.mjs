// Render every Mermaid diagram with mermaid-cli (mmdc) and fail on any parse or render error.
// Diagrams live in docs/diagrams/<area>-<name>.mmd; a page embeds one as a mermaid fence whose only
// line is --8<-- "diagrams/<name>.mmd" (pymdownx.snippets inserts it before the fence is parsed).
// Adapted from the reconstructor repository's tools/documentation/validate-mermaid.mjs.
import { existsSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { spawnSync } from "node:child_process";
import { dependencies, extractFences, markdownPaths, relativeName, repositoryDirectory } from "./markdown.mjs";

// Every page embeds .mmd files only: no diagram text inside a page.
const snippetLine = /^--8<-- "diagrams\/([A-Za-z0-9._-]+\.mmd)"$/;
// DIAGRAM-AUDIT-0's categories, coloured by javascripts/mermaid-palette.js through var(--ddon-*).
const categories = new Set(["foundation", "framework", "application", "external", "data", "host", "refused"]);
// The diagram types Zensical themes for light and dark (its diagrams page); experimental types
// such as architecture-beta and the C4 diagrams are refused.
const diagramTypes = new Set(["flowchart", "graph", "sequenceDiagram", "stateDiagram-v2", "classDiagram"]);

const diagramsDirectory = join(repositoryDirectory, "docs", "diagrams");
const diagramFiles = existsSync(diagramsDirectory)
  ? readdirSync(diagramsDirectory).filter((name) => name.endsWith(".mmd")).sort()
  : [];
const problems = [];
const referenced = new Set();
const inputs = [];

for (const path of markdownPaths()) {
  const name = relativeName(path);
  for (const fence of extractFences(readFileSync(path, "utf8"), name)) {
    if (fence.language !== "mermaid") continue;
    const lines = fence.content.split("\n").filter((line) => line.trim());
    const snippet = lines.length === 1 ? snippetLine.exec(lines[0].trim()) : null;
    if (snippet) {
      referenced.add(snippet[1]);
      if (!diagramFiles.includes(snippet[1])) problems.push(`${name}:${fence.line}: docs/diagrams/${snippet[1]} does not exist`);
    } else {
      problems.push(`${name}:${fence.line}: a mermaid fence holds one line, --8<-- "diagrams/<name>.mmd"; put the diagram in docs/diagrams/`);
    }
  }
}

for (const file of diagramFiles) {
  const label = `docs/diagrams/${file}`;
  const content = readFileSync(join(diagramsDirectory, file), "utf8");
  if (!referenced.has(file)) problems.push(`${label}: no page embeds it`);
  const kind = content.trim().split(/\s+/)[0];
  if (!diagramTypes.has(kind)) problems.push(`${label}:1: ${kind} is not one of ${[...diagramTypes].join(", ")}`);
  content.split(/\r?\n/).forEach((line, index) => {
    if (/^\s*box\s+(rgba?\(|hsla?\(|#[0-9A-Fa-f]{3})/.test(line)) {
      problems.push(`${label}:${index + 1}: no colours in a diagram; a sequence box takes only its label`);
    }
    if (/^\s*(classDef|style)\b.*\b(fill|stroke|color)\s*:/.test(line)) {
      problems.push(`${label}:${index + 1}: no colours in a diagram; assign a palette class (:::foundation and the others)`);
    }
    if (/^\s*themeCSS\s*:/.test(line)) problems.push(`${label}:${index + 1}: themeCSS in front matter is dropped; the palette shim colours the classes`);
    for (const match of line.matchAll(/:::([A-Za-z_][\w-]*)/g)) {
      if (!categories.has(match[1])) problems.push(`${label}:${index + 1}: :::${match[1]} is not a palette class (${[...categories].join(", ")})`);
    }
  });
  inputs.push({ label, content });
}

const directory = mkdtempSync(join(tmpdir(), "ddon-data-s2-mermaid-"));
const config = {};
if (process.env.PUPPETEER_EXECUTABLE_PATH) config.executablePath = process.env.PUPPETEER_EXECUTABLE_PATH;
const configPath = join(directory, "puppeteer.json");
writeFileSync(configPath, JSON.stringify(config));
const kinds = new Map();
let failures = 0;
try {
  inputs.forEach(({ label, content }, index) => {
    const kind = content.trim().split(/\s+/)[0];
    kinds.set(kind, (kinds.get(kind) || 0) + 1);
    const input = join(directory, `${index}.mmd`);
    writeFileSync(input, content);
    const result = spawnSync(process.execPath, [
      join(dependencies, "@mermaid-js/mermaid-cli/src/cli.js"),
      "--input", input, "--output", input + ".svg", "--quiet",
      "--puppeteerConfigFile", configPath,
    ], { encoding: "utf8", timeout: 60_000, maxBuffer: 1_048_576 });
    if (result.error || result.status !== 0) {
      console.error(`${label}: ${(result.error?.message || result.stderr || result.stdout || "Mermaid failed").trim()}`);
      failures += 1;
    }
  });
} finally {
  rmSync(directory, { recursive: true, force: true });
}
if (!inputs.length) throw new Error("No Mermaid diagrams found under docs/");
for (const problem of problems) console.error(problem);
const mermaidVersion = JSON.parse(readFileSync(join(dependencies, "mermaid/package.json"), "utf8")).version;
const cliVersion = JSON.parse(readFileSync(join(dependencies, "@mermaid-js/mermaid-cli/package.json"), "utf8")).version;
console.log(`Rendered ${inputs.length} Mermaid diagrams (${diagramFiles.length} .mmd files) with mermaid-cli ${cliVersion} (mermaid ${mermaidVersion}); ${failures} failed, ${problems.length} problems.`);
console.log(`Diagram types: ${[...kinds].map(([k, n]) => `${k} ${n}`).join(", ")}`);
// The site loads the Mermaid that zensical.toml pins; it must be the one mmdc checked with.
const toml = readFileSync(join(repositoryDirectory, "zensical.toml"), "utf8");
const pinned = /mermaid@([0-9][^/"]*)\/dist\/mermaid\.min\.js/.exec(toml)?.[1];
if (pinned !== mermaidVersion) {
  console.error(`zensical.toml pins Mermaid ${pinned ?? "nowhere"} but mmdc checks with ${mermaidVersion}: move the extra_javascript URL with the lock`);
  failures += 1;
}
process.exitCode = failures || problems.length ? 1 : 0;
