// Fail when a nav target in zensical.toml is missing, listed twice, or a page under docs/ is not in the nav.
import { checkNavigation } from "./markdown.mjs";

const { pages, problems } = checkNavigation();
for (const problem of problems) console.error(problem);
console.log(`Navigation: ${pages} pages; ${problems.length} problems.`);
process.exitCode = problems.length ? 1 : 0;
