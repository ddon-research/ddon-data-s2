# About these docs

The conventions every page here follows, for anyone who reads or writes them. They rest on [Diátaxis](https://diataxis.fr/) for the kinds of page, [arc42](https://docs.arc42.org/) for the architecture's sections and [Zensical](https://zensical.org/) for the site.

## The kinds of page (Diátaxis)

A page serves one need. Diátaxis's compass sorts them: does the page inform action or cognition, and does it serve study or work?

| Folder | Kind | Holds here | Never holds |
| --- | --- | --- | --- |
| `explanation/` | understanding, read away from the work | the arc42 architecture of the client: why the frameworks split as they do, how a frame runs, how resources live and die, why PC and PS4 files differ | field tables, step lists |
| `reference/` | facts looked up during the work | file layouts (ARC, [ARCC](reference/glossary.md#arcc), ARCS, [XFS](reference/glossary.md#xfs), [rTbl2](reference/glossary.md#rtbl2)), the source tree, versions and [extensions](reference/glossary.md#extension), the resource classes, the glossary | argument, steps |
| `how-to/` | steps toward one goal for a reader who knows the basics | find a class and its bodies, read an rTbl2 table, list an archive's entries | background a step does not need |
| `tutorials/` | none | | |

There is no tutorial. A tutorial is a lesson guaranteed to succeed on a fixed input, and the client offers none yet that a reader can run end to end without the reconstructor's tooling and the game's files. The how-to guides assume both are at hand. A tutorial will be written when a self-contained exercise exists.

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

## Disclaimers for partial reconstruction

The reconstruction is not complete, so a page or section whose subsystem is only partly reconstructed opens with an admonition:

```text
!!! warning "Partial"
    What is reconstructed, with its count; what is not; and whether the section rests on bodies or only on names and structure.
```

- **One reconstruction.** The totals on these pages come from one reconstruction of the client, exported to [`recompilation/src/`](/recompilation/src/); they are the reconstruction's own, from the export's record `recompilation/export.json`. This page and the [Home](index.md) page name its date once, in the paragraph below, which is generated from that record; no other page repeats it.

    --8<-- "export-totals.md"

    A subsystem's count (the methods with code of its classes, how many have a body and how many are a [stub](reference/glossary.md#stub)) was taken over the previous reconstruction, of 2026-11-28, and has not been taken again. It was counted over the reconstruction's sources as written before the export, where each method with code carries its address and a stub carries `DDON_STUB`. The exported sources leave the address lines out: `export.json`'s `methods` gives each method with code by its address in the binary. The grouping into subsystems is the docs' own, by file name.
- **Telling the tiers apart.** In the exported sources, a body rendered from the binary's code but not proven equal to it opens with the line `// Approximate from the ELF` (an [approximate body](reference/glossary.md#approximate-body)), and a body that holds `DDON_STUB("…")` and nothing else is a stub. Every other body carries no mark: it is proven equal to the binary, recorded, or a single return as in the binary. The export's record, `recompilation/export.json`, gives each method with code its tier by its address in the binary (`methods[].tier`: `proven`, `approximate`, `recorded`, `recorded_harness`, `recorded_generic`, `recorded_inline`, `empty` or `stubs`).
- **The reconstruction's scope.** It starts from its *roots*, the resource classes and the client's packet classes (every `C2S_`, `S2C_`, `C2L_` and `L2C_` class of the exported `Protocol/` headers), and holds their type closure: every class their headers need, which reaches most frameworks, but not every class of the executable. A subsystem outside that closure appears only through the compile units and symbols.
- **Names and structure.** A section whose bodies are mostly stubs says that it rests on declarations (classes, members, enumerators, vtable slots) and not on code.

## The evidence rule

- Every statement rests on something named: a DWARF compile unit or source path, a class or member from DWARF, a reconstructed body, a symbol, or a file on disk.
- The authority is the PS4 ELF's DWARF, build 02020005, and the bodies rendered from its code. The reconstructed headers and sources under [`recompilation/src/`](/recompilation/src/) carry those DWARF facts, grouped by the DWARF source path (`MT/`, `XFramework/`, [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/)).
- IDA's output, the [packet](reference/glossary.md#packet) list in `packets/` and the recompilation's host code corroborate only.
- A claim that rests on a name alone is marked *[inferred](reference/glossary.md#inferred)* in the text. A claim read from IDA is inferred too, and says so: by the mark, or, for a passage read whole from IDA, by naming IDA at the passage's start ("In IDA's decompilation, …", "(IDA)") under a Partial banner that names the stubs it stands in for. The prefix conventions (`s` for a system, `u` for a unit, `r` for a resource) are such inferences wherever DWARF's inheritance does not confirm them.
- Source paths are written as text: [`XFramework/sResource.h`](/recompilation/src/XFramework/sResource.h) names the reconstructed header of that DWARF path. The compile units record their paths on Capcom's Windows build machine (`DW_AT_comp_dir`, `DW_AT_name`), with backslashes; the pages give that spelling only in the [source tree](reference/source-tree.md) and the [architecture overview](explanation/architecture/index.md)'s build tree, and elsewhere link the reconstructed folder, or write the path with forward slashes and say so where a tree is not reconstructed.
- Resource paths are spelled as the game's code spells them, with backslashes on every platform, so a search of the binary finds them as written. A path inside an archive is relative to its pack's folder, `nativePC/rom/<pack>/`, and where the pack matters its name comes first: `base: etc\itemlist.ipa` is the file `etc\itemlist.ipa` in the archive `nativePC/rom/base.arc`, and `nativePC/rom/base/etc/itemlist.ipa` once unpacked. An archive's own path, such as `EM\EM010100.arc`, is relative to `nativePC/rom/`.

## Writing

[Writing these pages](about/writing.md) is the style guide: an explanation page tells a story in connected sentences, names no project internals, gives no date of its own and explains each reconstruction term where it first uses it. In short:

- Plain words for reverse engineers and C++ programmers; a term used on two pages goes in the [glossary](reference/glossary.md).
- No history of the reconstruction and no status chatter beyond the disclaimers.
- Diagrams are Mermaid, checked by [`tools/docs/validate-mermaid.mjs`](/tools/docs/validate-mermaid.mjs) with mermaid-cli and rendered on the site by the Mermaid that Zensical loads. Each stays small; a picture that needs hand-placed groups is a candidate for a later drawing.
- British spelling with -ize; ISO 8601 dates.
