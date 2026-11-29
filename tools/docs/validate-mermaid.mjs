// Render every Mermaid diagram with mermaid-cli (mmdc) and fail on any parse or render error.
// Diagrams live in docs/diagrams/<area>-<name>.mmd; a page embeds one as a mermaid fence whose only
// line is --8<-- "diagrams/<name>.mmd" (pymdownx.snippets inserts it before the fence is parsed).
// Adapted from the reconstructor repository's tools/documentation/validate-mermaid.mjs.
import { createHash } from "node:crypto";
import { existsSync, mkdirSync, readdirSync, readFileSync, renameSync, writeFileSync } from "node:fs";
import { availableParallelism } from "node:os";
import { join } from "node:path";
import { pathToFileURL } from "node:url";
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

// One headless browser renders every diagram, DOCS_MERMAID_JOBS pages at a time, through
// mermaid-cli's own renderMermaid with mmdc's defaults (headless shell, white background, the
// default theme). A process and a browser per diagram took about 2.5 s each, 13 minutes for 361;
// one browser takes about 100 s, and more than 8 pages at a time gains nothing.
// DOCS_MERMAID_CACHE (check.sh sets it, shared by every worktree) keeps one empty file per diagram
// that rendered, named for the hash of its text and the mermaid and mermaid-cli versions: the
// same text through the same versions renders the same, so only a new or changed diagram renders.
const mermaidVersion = JSON.parse(readFileSync(join(dependencies, "mermaid/package.json"), "utf8")).version;
const cliVersion = JSON.parse(readFileSync(join(dependencies, "@mermaid-js/mermaid-cli/package.json"), "utf8")).version;
const passCache = process.env.DOCS_MERMAID_CACHE;
const passKey = (content) => createHash("sha256").update(`${cliVersion}\0${mermaidVersion}\0${content}`).digest("hex");
const passed = (content) => passCache && existsSync(join(passCache, passKey(content)));
const recordPass = (content) => {
  if (!passCache) return;
  mkdirSync(passCache, { recursive: true });
  const temporary = join(passCache, `${passKey(content)}.${process.pid}`);
  writeFileSync(temporary, "");
  renameSync(temporary, join(passCache, passKey(content)));
};
const jobs = Math.max(1, Number(process.env.DOCS_MERMAID_JOBS) || Math.min(8, availableParallelism()));
const timeoutMs = 60_000;
const kinds = new Map();
let failures = 0;
for (const { content } of inputs) {
  const kind = content.trim().split(/\s+/)[0];
  kinds.set(kind, (kinds.get(kind) || 0) + 1);
}
const pending = inputs.filter(({ content }) => !passed(content));
if (pending.length) {
  const mermaidCli = await import(pathToFileURL(join(dependencies, "@mermaid-js/mermaid-cli/src/index.js")).href);
  const { default: puppeteer } = await import(pathToFileURL(join(dependencies, "puppeteer/lib/puppeteer/puppeteer.js")).href);
  const launch = { headless: "shell" };
  if (process.env.PUPPETEER_EXECUTABLE_PATH) launch.executablePath = process.env.PUPPETEER_EXECUTABLE_PATH;
  const browser = await puppeteer.launch(launch);
  try {
    let next = 0;
    const worker = async () => {
      while (next < pending.length) {
        const { label, content } = pending[next++];
        let timer;
        const timeout = new Promise((_, reject) => {
          timer = setTimeout(() => reject(new Error(`no result in ${timeoutMs / 1000} s`)), timeoutMs);
        });
        const started = performance.now();
        try {
          await Promise.race([mermaidCli.renderMermaid(browser, content, "svg", { backgroundColor: "white", mermaidConfig: {} }), timeout]);
          recordPass(content);
        } catch (error) {
          // A failure names itself even with no message: the error's kind (a browser that went
          // away under load rejects with a bare TargetCloseError or ProtocolError), whether the
          // browser is still connected, and how long the diagram ran.
          const seconds = ((performance.now() - started) / 1000).toFixed(1);
          const message = String(error?.message ?? "").trim();
          const kind = error?.name || error?.constructor?.name || typeof error;
          const said = message || `${kind} with no message (${JSON.stringify(error) ?? String(error)})`;
          const connected = browser.connected === false ? "; the browser is no longer connected" : "";
          console.error(`${label}: ${said}, after ${seconds} s${connected}`);
          failures += 1;
        } finally {
          clearTimeout(timer);
        }
      }
    };
    await Promise.all(Array.from({ length: Math.min(jobs, pending.length) }, worker));
  } finally {
    await browser.close();
  }
}
if (!inputs.length) throw new Error("No Mermaid diagrams found under docs/");
for (const problem of problems) console.error(problem);
console.log(`Checked ${inputs.length} Mermaid diagrams (${diagramFiles.length} .mmd files) with mermaid-cli ${cliVersion} (mermaid ${mermaidVersion}): ${pending.length} rendered, ${inputs.length - pending.length} unchanged since they last rendered; ${failures} failed, ${problems.length} problems.`);
console.log(`Diagram types: ${[...kinds].map(([k, n]) => `${k} ${n}`).join(", ")}`);
// The site loads the Mermaid that zensical.toml pins; it must be the one mmdc checked with.
const toml = readFileSync(join(repositoryDirectory, "zensical.toml"), "utf8");
const pinned = /mermaid@([0-9][^/"]*)\/dist\/mermaid\.min\.js/.exec(toml)?.[1];
if (pinned !== mermaidVersion) {
  console.error(`zensical.toml pins Mermaid ${pinned ?? "nowhere"} but mmdc checks with ${mermaidVersion}: move the extra_javascript URL with the lock`);
  failures += 1;
}
process.exitCode = failures || problems.length ? 1 : 0;
