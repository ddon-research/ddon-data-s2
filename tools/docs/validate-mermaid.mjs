// Render every Mermaid fence under docs/ with mermaid-cli (mmdc) and fail on any parse or render error.
// Adapted from the reconstructor repository's tools/documentation/validate-mermaid.mjs.
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { spawnSync } from "node:child_process";
import { dependencies, extractFences, markdownPaths, relativeName, repositoryDirectory } from "./markdown.mjs";

const directory = mkdtempSync(join(tmpdir(), "ddon-data-s2-mermaid-"));
const config = {};
if (process.env.PUPPETEER_EXECUTABLE_PATH) config.executablePath = process.env.PUPPETEER_EXECUTABLE_PATH;
const configPath = join(directory, "puppeteer.json");
writeFileSync(configPath, JSON.stringify(config));
const kinds = new Map();
let diagrams = 0;
let failures = 0;
try {
  for (const path of markdownPaths()) {
    for (const fence of extractFences(readFileSync(path, "utf8"), relativeName(path))) {
      if (fence.language !== "mermaid") continue;
      diagrams += 1;
      const kind = fence.content.trim().split(/\s+/)[0];
      kinds.set(kind, (kinds.get(kind) || 0) + 1);
      const input = join(directory, `${diagrams}.mmd`);
      writeFileSync(input, fence.content);
      const result = spawnSync(process.execPath, [
        join(dependencies, "@mermaid-js/mermaid-cli/src/cli.js"),
        "--input", input, "--output", input + ".svg", "--quiet",
        "--puppeteerConfigFile", configPath,
      ], { encoding: "utf8", timeout: 60_000, maxBuffer: 1_048_576 });
      if (result.error || result.status !== 0) {
        console.error(`${relativeName(path)}:${fence.line}: ${(result.error?.message || result.stderr || result.stdout || "Mermaid failed").trim()}`);
        failures += 1;
      }
    }
  }
} finally {
  rmSync(directory, { recursive: true, force: true });
}
if (!diagrams) throw new Error("No Mermaid diagrams found under docs/");
const mermaidVersion = JSON.parse(readFileSync(join(dependencies, "mermaid/package.json"), "utf8")).version;
const cliVersion = JSON.parse(readFileSync(join(dependencies, "@mermaid-js/mermaid-cli/package.json"), "utf8")).version;
console.log(`Rendered ${diagrams} Mermaid diagrams with mermaid-cli ${cliVersion} (mermaid ${mermaidVersion}); ${failures} failed.`);
console.log(`Diagram types: ${[...kinds].map(([k, n]) => `${k} ${n}`).join(", ")}`);
// The site loads the Mermaid that zensical.toml pins; it must be the one mmdc checked with.
const toml = readFileSync(join(repositoryDirectory, "zensical.toml"), "utf8");
const pinned = /mermaid@([0-9][^/"]*)\/dist\/mermaid\.min\.js/.exec(toml)?.[1];
if (pinned !== mermaidVersion) {
  console.error(`zensical.toml pins Mermaid ${pinned ?? "nowhere"} but mmdc checks with ${mermaidVersion}: move the extra_javascript URL with the lock`);
  failures += 1;
}
process.exitCode = failures ? 1 : 0;
