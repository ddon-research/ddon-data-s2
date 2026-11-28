---
status: partial
---

<!--
The class-page template. zensical.toml's exclude_docs keeps this file out of the build.
Copy it by hand to docs/reference/resource-classes/<category-slug>/<class>.md and write each
section from the evidence; leave out a section with no evidence instead of padding it.

- Front matter: `status: reconstructed` when classes.tsv's status is `whole`, otherwise
  `status: partial`.
- Evidence: classes.tsv (the census), categories.tsv, edges-dwarf.tsv and edges-files.tsv,
  algorithms.tsv and samples.tsv (the graph), and the reconstruction's header and bodies.
  DWARF is authoritative; a statement that rests on names is marked *inferred*.
- Link the shared formats (archive, XFS, rTbl2) and the explanation pages; do not repeat them.
- Add the class to its category's index table: class, extension, status, one-line purpose.
- A diagram goes in docs/diagrams/<area>-<name>.mmd with plain palette classes (`:::foundation`,
  framework, application, external, data, host, refused) and no colours, and the page embeds it
  as a mermaid fence whose only line is: --8<-- "diagrams/<area>-<name>.mmd"
  (tools/docs/validate-mermaid.mjs refuses any other fence).
-->

# rExample

One sentence on what the files are for, from the members, the load and the files themselves *([inferred](../glossary.md#inferred) where it rests on names)*.

## At a glance

| | |
| --- | --- |
| Extension | `.ext` |
| Version | the constant and where it sits (`u32` at 0x0 for [rTbl2](../glossary.md#rtbl2)), or "none; client build 02020005" |
| [DTI](../glossary.md#dti) id | `0x00000000` |
| [Base chain](../glossary.md#base-chain) | `rExample : cResource : MtObject` |
| Category | [Category](index.md) |
| Header | `recompilation/src/<tree>/rExample.h` |

## Status

!!! warning "Partial"
    What is missing: the files that do not load, the [round trips](../glossary.md#round-trip) that fail, or the scope rule that leaves the class out. Only when the class is not whole.

| | |
| --- | --- |
| In scope | yes or no, and the rule |
| Files | loose files; archive entries |
| Load and save code | load: out-of-line, inlined or absent; save: the same |
| Load | files ok of files |
| Save | own and derived round trips |
| Status | the [census](../glossary.md#census) status and its reason |

## Inner workings

What `load` reads, in order (headers, counts, records, inner resources), with the members it fills and the bodies by function and address; then what `save` writes. Link the format page when the class uses a family.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loads or holds | [rOther](../category/rOther.md) | member, load-call, path or DTI in files |
| loaded or held by | [rOther](../category/rOther.md) | the same |

## Algorithms

The algorithm rows that name the class or its family: what it is, the standard, and what the client changes.

## Layout differences

PS4 against PC, and how the host translates the PC files at staging.

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `nativePC/rom/<path>` or `<archive>.arc:<entry>` | 0 | `<folder>` |
