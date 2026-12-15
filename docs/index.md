# DDON client documentation

These pages describe the Dragon's Dogma Online client itself: how the PS4 build 02020005 is put together, which framework owns which concern, how a frame runs, and how the client loads its resource files; what each of the game's features (quests, pawns, items, parties and the rest) holds and reads; and, for lookup, the class behind each kind of file, the meaning of the fields inside it, and the name behind an id. They are for reverse engineers and C++ programmers who want to read or reuse the reconstructed client. Start with [About these docs](about.md) for the conventions, then the [architecture overview](explanation/architecture/index.md).

!!! warning "Partial"
    The reconstruction is not complete, and covers the type closure of its roots, not the whole executable: the resource classes and the client's packet classes (the exported `Protocol/UserSession/C2S.h` and `S2C.h` define every one of DWARF's 528 client-to-server and 781 server-to-client classes). Each page says what its subsystem has and lacks.

    --8<-- "export-totals.md"

For the differences between the PS4 build and the two playable Windows clients,
see [Why keep the PC binaries?](explanation/pc-binaries.md).

## Three homes

The project keeps three sets of documents apart:

| Home | Holds |
| --- | --- |
| This repository, `docs/` | the client: its architecture, subsystems, resource formats and classes |
| [The reconstructor's repository](https://github.com/ddon-research/ddon-dwarf-reconstructor-rust), its `docs/` | the tool that reconstructs the client from the [ELF](reference/glossary.md#elf)'s [DWARF](reference/glossary.md#dwarf): its pipeline, oracles, gates and commands |
| `recompilation/README.md` in this repository | the exported recompilation project: how to build and run the reconstructed sources |

A page here never documents the reconstructor's internals; it names the evidence a statement rests on (a DWARF source path, a class, a body, a file) and leaves the tool to its own documentation.

## Where to go

| You want to | Read |
| --- | --- |
| understand the client as a whole | [Architecture overview](explanation/architecture/index.md) |
| see which framework owns a concern | [Frameworks and their boundary](explanation/architecture/frameworks.md) |
| follow one frame | [Main loop and threads](explanation/architecture/main-loop/index.md) |
| understand resource loading | [Resource lifecycle](explanation/resources/lifecycle.md) |
| see what a feature does (quests, pawns, items, parties…) | [Features](explanation/features/index.md) |
| find a file's class | [Resource classes](reference/resource-classes/index.md) |
| learn what a field in a file means | [Data classes](reference/data-classes/index.md) |
| find the name behind an id | [Names](reference/names/index.md) |
| look up a file format | [Archive](reference/formats/archive.md), [XFS](reference/formats/xfs.md), [rTbl2](reference/formats/rtbl2.md) |
| read a table file by hand | [Read an rTbl2 table's head](how-to/read-an-rtbl2-table.md) |
| list an archive by hand | [List an archive's header](how-to/list-an-archive.md) |
| find a class in the reconstructed sources | [Find a class](how-to/find-a-class.md) |
| look up a term | [Glossary](reference/glossary.md) |

## Building these pages

`bash tools/docs/check.sh` checks the navigation, renders every Mermaid diagram with mermaid-cli and runs the strict Zensical build into `tools/docs/site/`.
