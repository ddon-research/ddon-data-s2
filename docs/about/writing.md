# Writing these pages

These pages are read by people who want to understand Dragon's Dogma Online's client: reverse engineers and C++ programmers who know the game. This page is the style every page follows, so that a reader can follow an argument from start to end instead of decoding a list of facts. [About these docs](../about.md) gives the kinds of page and the evidence rule that this style serves.

## An explanation page tells a story

A page under *Explanation* answers one question about the game, such as how a [quest](../reference/glossary.md#quest) advances or how a [stage](../reference/glossary.md#stage) decides what stands in it. Each section opens with what the reader will learn there and why it matters in the game. It then explains, in connected sentences, how the parts work together: what happens, in which order, and which part reads what another part wrote.

A fact belongs in a sentence that says why it matters. "The server sends the quest's steps, and the client only checks the conditions it is given" tells the reader something; "`CDataQuestProcessState`, `CDataQuestCommand`, `m_usProcessNo`" does not, until a sentence connects them.

Lists and tables have their place. A list is for items that are truly parallel, such as the five states of a quest process. A table is for data the reader looks up, such as which resource class each kind of file holds. Neither replaces the paragraph that says what the items have in common.

## No runs of files or facts

Where a paragraph would string file names, class names or counts together, say what they have in common and give one or two examples, then link the reference page that lists them all. "Each quest keeps its own files in an archive named after its number, for example its texts and its stage placements; [the quest numbers](../reference/quests/numbers.md) lists them" reads better than ten file names in a row.

## The game's terms, not the project's

The pages describe the game, never the work that produced them. They name no work package, task or backlog number, no internal script or its path, no spec, train or run of the reconstruction. A fact is written in the game's terms: what the client does, which class does it, which file it reads.

Where a section rested only on the project's own process, keep its conclusion and drop the process. Where nothing would be left, write "*This section is under construction.*" or drop the section.

## One date

The [Home](../index.md) page and [About these docs](../about.md) say once which reconstruction of the client the pages come from. No other page repeats that date. A count on a page is a count of that same reconstruction, and needs no date of its own.

## Words a reader cannot know

A term from the reconstruction, rather than from the game or C++, is explained where it is first used on a page, with a short clause and a link to the [glossary](../reference/glossary.md). Examples are a *root* (one of the resource classes the reconstruction starts from), a *[stub](../reference/glossary.md#stub)* (a method whose body is not recovered) and a *rendered* body (a method the reconstruction gives real code).

"Slot" has a game meaning, an equipment or storage position, and two technical ones. The pages use plain "slot" only for the game's own sense. A virtual function is "vtable slot 21" at least at first use, with its gloss: the 22nd entry, counting from 0, of the class's table of virtual functions, the entry a call through a base-class pointer uses. An array element is an element or an entry.

## Inferred stays marked

A statement drawn from names or structure rather than from a declaration or a proven body is marked *[inferred](../reference/glossary.md#inferred)*, with its source in the reader's terms: "*inferred from the field names*", "*inferred from the file paths*". A mark is never dropped in a rewrite.

## Form

- Plain words; a term used on two pages goes in the [glossary](../reference/glossary.md), whose row is also the term's hover on every page.
- Diagrams are Mermaid, each small, with the sentence before it saying what question it answers and what an arrow means. [`tools/docs/validate-mermaid.mjs`](/tools/docs/validate-mermaid.mjs) checks them with mermaid-cli.
- A file of the repository is named by its short path and linked from the repository's root: a header as [`MT/MtObject.h`](/recompilation/src/MT/MtObject.h), with `#L12` or `#L12-L40` for lines. The link opens the file in an editor and on GitHub as written, and on the site it opens the file at the commit the site was built from; a short path in a code span that names one tracked file is linked on the site too. The docs check refuses a link to a file the repository does not track and a line past a file's end.
- British spelling with -ize; ISO 8601 dates.
