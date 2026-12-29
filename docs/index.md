# DDON client documentation

These pages explain how the client of Dragon's Dogma Online works, the program that runs on the player's machine. They describe its PS4 build 02020005, of season 2. They are for reverse engineers and C++ programmers who want to understand the client, read its files or reuse its code.

The pages rest on a reconstruction of the client: C++ written back from the machine code and the debug information of the PS4 executable. Here you can

- read how the client is built, how a frame runs, and what each of the game's features (quests, pawns, items, parties and the rest) holds and reads;
- look up the class behind each kind of file, the meaning of the fields inside it, and the name behind an id;
- build the C++ sources in [`recompilation/`](/recompilation/), load the game's files with them, and change a function.

Nothing here starts the game.

!!! warning "Partial"
    The reconstruction is not complete. A function is *proven* when its C++, compiled with the compiler release that built the game, does the same as the game's machine code. [How far the reconstruction goes](about.md#how-far-the-reconstruction-goes) counts small and large functions apart and says what a proof leaves open. Each page says what its subsystem lacks.

    --8<-- "export-totals.md"

    Every one of the 528 client-to-server and 781 server-to-client packet classes is defined.

For the differences between the PS4 build and the two playable Windows clients,
see [Why keep the PC binaries?](explanation/pc-binaries.md).

## Where the parts are

| In this repository | Holds |
| --- | --- |
| `docs/` | the client: its architecture, subsystems, resource formats and classes |
| `recompilation/`, beginning with its `README.md` | the reconstructed sources: how to build, run and change them |

The program that wrote the sources is private. A page here names the evidence a statement rests on: a [DWARF](reference/glossary.md#dwarf) source path, a class, a body or a file.

## Where to go

| You want to | Read |
| --- | --- |
| know how far the reconstruction goes and how the pages mark what is uncertain | [About these docs](about.md) |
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
| turn the PC client's files into text | [Extract the full client](how-to/extract-the-full-client.md) |
| look up a term | [Glossary](reference/glossary.md) |
