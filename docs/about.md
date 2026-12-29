# About these docs

How far the reconstruction of the client goes, how the pages mark what is missing or uncertain, and the conventions that every page follows. For anyone who reads or writes these pages; [Home](index.md) says what they are about.

The conventions rest on [Diátaxis](https://diataxis.fr/) for the kinds of page, [arc42](https://docs.arc42.org/) for the architecture's sections and [Zensical](https://zensical.org/) for the site.

## How far the reconstruction goes

The PS4 client's debug information describes 81,692 functions with machine code. 1,282 of them belong to a licensed library, the web browser that opens inside the game, which was left out of the work. The other 80,410 are the game's own, its engine included:

| The game's functions | Functions | Proven | Not proven | Proven share of their machine code |
| --- | ---: | ---: | ---: | ---: |
| under 2 KB | 78,913 | 77,071 | 1,842 | 89.8 % |
| 2 KB and more | 1,497 | 486 | 1,011 | 30.7 % |
| all | 80,410 | 77,557 (96.5 %) | 2,853 | 71.2 % |

So nearly every small function is proven, and most of the large ones are not. The large ones are few, but they hold three quarters of the machine code that is not proven. The [table of functions](/recompilation/data/functions.tsv) names each one with its state.

**Proven** means that the function's C++, compiled with the compiler release that built the game, was compared with the game's machine code and does the same. It leaves two things open:

- **The original source.** The names of classes, members, functions and most local variables come from the debug information. Any other name, a cast or a comment is the reconstruction's own.
- **The running game.** Nothing here starts the client. Only the functions that a load or a save of a resource file reaches have been run.

A function that is not proven can still have a body. That body may differ from the game in what it does.

The reconstruction rests at this state. There is no date for more and no promise of any. Anyone may fork the repository and go on from here; changes are not merged back.

## The kinds of page (Diátaxis)

A page serves one need. Diátaxis's compass sorts them: does the page inform action or cognition, and does it serve study or work?

| Folder | Kind | Holds here | Never holds |
| --- | --- | --- | --- |
| `explanation/` | understanding, read away from the work | the arc42 architecture of the client: why the frameworks split as they do, how a frame runs, how resources live and die, why PC and PS4 files differ | field tables, step lists |
| `reference/` | facts looked up during the work | file layouts (ARC, [ARCC](reference/glossary.md#arcc), ARCS, [XFS](reference/glossary.md#xfs), [rTbl2](reference/glossary.md#rtbl2)), the source tree, versions and [extensions](reference/glossary.md#extension), the resource classes, the glossary | argument, steps |
| `how-to/` | steps toward one goal for a reader who knows the basics | find a class and its bodies, read an rTbl2 table, list an archive's entries | background a step does not need |
| `tutorials/` | none | | |

There is no tutorial. The nearest is the quick start of the [rebuilt project](https://github.com/ddon-research/ddon-data-s2/tree/main/recompilation), which builds the code and then loads and saves one file of the game. The how-to guides say what each one needs.

## The architecture (arc42)

The architecture is arc42 9.1, adapted to a client that is reverse-engineered rather than designed here. A section is kept only where the binary gives evidence for it; arc42's own guidance is to document what readers need and no more.

| arc42 section | Here | Why |
| --- | --- | --- |
| 1 Introduction and goals | [overview](explanation/architecture/index.md#1-introduction-and-goals), purpose and readers only | The original team's quality goals and stakeholders are unknown. No document of theirs survives in the binary, so none is invented. |
| 2 Constraints | [overview](explanation/architecture/index.md#2-constraints) | The platform, compiler and SDK are recorded in the [ELF](reference/glossary.md#elf). |
| 3 Context and scope | [overview](explanation/architecture/index.md#3-context-and-scope) | The servers and services the client talks to show in its classes. |
| 4 Solution strategy | [overview](explanation/architecture/index.md#4-solution-strategy) | Stated as what the code shows (a framework split, singleton systems, a fixed frame order), never as a reason the original team gave. |
| 5 Building blocks | the overview's level 1, then one page per subsystem | The source tree in [DWARF](reference/glossary.md#dwarf) gives the decomposition directly. |
| 6 Runtime view | [Main loop and threads](explanation/architecture/main-loop/index.md), [Resource lifecycle](explanation/resources/lifecycle.md), the sequence diagrams on the subsystem pages | |
| 7 Deployment | [overview](explanation/architecture/index.md#7-deployment) | One process on the console and its servers; short. |
| 8 Cross-cutting concepts | [Cross-cutting concepts](explanation/architecture/concepts.md) | The type registry, object model, allocators and properties every block uses. |
| 9 Decisions | not kept | No decision record of the original team exists. A choice the code shows is described where it applies. |
| 10 Quality requirements | not kept | Unknown, as for section 1. |
| 11 Risks and technical debt | not kept for the client | The reconstruction's own gaps are the disclaimers on each page, not the client's risks. |
| 12 Glossary | [Glossary](reference/glossary.md) | |

## How a page marks what is missing

A page or section whose subsystem is only partly reconstructed opens with an admonition:

```text
!!! warning "Partial"
    Whether the section rests on bodies or only on names and structure, and which of the functions it names have no body.
```

- **One reconstruction.** The totals on these pages come from one reconstruction of the client: the sources in [`recompilation/src/`](/recompilation/src/) and their records in `recompilation/data/`. The paragraph below gives its date and its totals. It counts every function that the debug information describes, the licensed library's too, while the table above counts the game's own.

    --8<-- "export-totals.md"

    To count a subsystem yourself, search [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) for its classes: it gives each function's name, address, size, state and file.
- **Telling the bodies apart.** In the sources, a body that opens with `// Approximate from the ELF` was derived by rule (an [approximate body](reference/glossary.md#approximate-body)), and one that holds `DDON_STUB("…")` is a [stub](reference/glossary.md#stub). A body without a mark is not always proven, so the table decides: [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives each function the state `proven`, `written` (a body that is not proven), `stub`, `missing` (no definition) or `no-debug-info`.
- **The reconstruction's scope.** It defines nearly every function that the debug information describes, in every part of the game. A function without debug information appears only by its name, address and size.
- **Names and structure.** A section whose bodies are mostly stubs says that it rests on declarations (classes, members, enumerators, vtable slots) and not on code.

## The evidence rule

- Every statement rests on something named: a DWARF compile unit or source path, a class or member from DWARF, a reconstructed body, a symbol, or a file on disk.
- The authority is the PS4 ELF's DWARF, build 02020005, and the bodies rendered from its code. The reconstructed headers and sources under [`recompilation/src/`](/recompilation/src/) carry those DWARF facts, grouped by the DWARF source path (`MT/`, `XFramework/`, [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/)).
- IDA's output, the [packet](reference/glossary.md#packet) list in `packets/` and the recompilation's host code corroborate only.
- A claim that rests on a name alone is marked *[inferred](reference/glossary.md#inferred)* in the text. A claim read from IDA is inferred too, and says so: by the mark, or, for a passage read whole from IDA, by naming IDA at the passage's start ("In IDA's decompilation, …", "(IDA)") under a Partial banner that says how far to trust it. The prefix conventions (`s` for a system, `u` for a unit, `r` for a resource) are such inferences wherever DWARF's inheritance does not confirm them.
- Source paths are written as text: [`XFramework/sResource.h`](/recompilation/src/XFramework/sResource.h) names the reconstructed header of that DWARF path. The compile units record their paths on Capcom's Windows build machine (`DW_AT_comp_dir`, `DW_AT_name`), with backslashes; the pages give that spelling only in the [source tree](reference/source-tree.md) and the [architecture overview](explanation/architecture/index.md)'s build tree, and elsewhere link the reconstructed folder, or write the path with forward slashes and say so where a tree is not reconstructed.
- Resource paths are spelled as the game's code spells them, with backslashes on every platform, so a search of the binary finds them as written. A path inside an archive is relative to its pack's folder, `nativePC/rom/<pack>/`, and where the pack matters its name comes first: `base: etc\itemlist.ipa` is the file `etc\itemlist.ipa` in the archive `nativePC/rom/base.arc`, and `nativePC/rom/base/etc/itemlist.ipa` once unpacked. An archive's own path, such as `EM\EM010100.arc`, is relative to `nativePC/rom/`.

## Writing

[Writing these pages](about/writing.md) is the style guide: an explanation page tells a story in connected sentences, names no project internals, gives no date of its own and explains each reconstruction term where it first uses it. In short:

- Plain words for reverse engineers and C++ programmers; a term used on two pages goes in the [glossary](reference/glossary.md).
- No history of the reconstruction and no status chatter beyond the disclaimers.
- Diagrams are Mermaid, checked by [`tools/docs/validate-mermaid.mjs`](/tools/docs/validate-mermaid.mjs) with mermaid-cli and rendered on the site by the Mermaid that Zensical loads. Each stays small; a picture that needs hand-placed groups is a candidate for a later drawing.
- British spelling with -ize; ISO 8601 dates.
