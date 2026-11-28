# Glossary

Terms these pages use, in alphabetical order. A page links a term here at its first use.

| Term | Meaning |
| --- | --- |
| ARCC, ARCS | the encrypted archive and the id-list archive ([Archive](formats/archive.md)) |
| Area | an `sArea` scene: the title, the lobby, a field; the game's top-level mode |
| <a id="body"></a>Body | the code of one function. A *reconstructed* body is C++ written back from the ELF's machine code; an *approximate* body is rendered from the machine code but not proven equal to it; a *recorded* body is one written by hand and checked against the ELF or by loading the files; a *proven* body compiles to code equivalent to the ELF's |
| <a id="bundle"></a>Bundle | the reconstructor's output for one run: the `.h` and `.cpp` files with their sidecars; `recompilation/src/` is exported from one |
| <a id="census"></a>Census | the resource census: for each of the 291 [roots](#root), its files in the PC client, how many load, and how many [round-trip](#round-trip) |
| <a id="closure"></a>Closure | the type closure of the [roots](#root): the roots and every class their declarations need, transitively. The reconstruction covers this closure, not the whole executable |
| CU | a compile unit: one `.cpp` file as DWARF records it |
| <a id="dti"></a>DTI | `MtDTI`, MT's run-time type record; its 32-bit id names a class in files ([Concepts](../explanation/architecture/concepts.md#the-type-registry-mtdti)) |
| DWARF | the debug information in the PS4 ELF: the evidence for every class, member and offset |
| Ext class | a game class that extends a framework system, named with `Ext` (`sSoundExt` extends `sSound`) |
| Extension | the file type a resource class returns from `getExt` |
| <a id="harness"></a>Harness | the reconstructor's host program that runs the reconstructed `load` and `save` over the game's files; its results test the reconstruction, not the game |
| Harness-verified | a reconstructed [body](#body) that loads and round-trips the game's files on the harness but is not proven equivalent to the ELF's code |
| <a id="host"></a>Host | the part of the [harness](#harness) that stands in for the rest of the client: it opens the files, answers the calls a `load` makes outside its class, and translates the PC files' 32-bit layouts to the PS4's 64-bit ones where they differ |
| <a id="inferred"></a>Inferred | a statement drawn from names or structure, not from a declaration or a proven body; these pages mark each one *(inferred …)* |
| <a id="load-and-save"></a>Load, save | a resource class's virtual functions that read its file into the object (`load`, often through `loadCore`) and write the object back to a file (`save`) |
| Move line | one of `sUnit`'s 64 lists of units, stepped in order each frame |
| MT | Capcom's base library (`capdev200\MT`): objects, types, memory, streams, maths |
| PC client | Dragon's Dogma Online for Windows, build 02030004: the source of the files on disk |
| <a id="placeholder"></a>Placeholder | an empty resource the [harness](#harness) hands to a `load` that asks for a file the PC client does not have |
| Property | a field an `MtObject` lists through `createProperty`, which the serializer and the debug UI use |
| PS4 client | Dragon's Dogma Online for PS4, build 02020005: the ELF these pages describe |
| <a id="reader"></a>Reader | the function that reads a format's bytes: a class's `load` or `loadCore`, or ddon-extractor's parser for the same file |
| <a id="rendered-body"></a>Rendered body | a [body](#body) the reconstruction wrote out as C++, as opposed to a [stub](#stub) |
| Resource | an object of a `cResource` subclass: one loaded file |
| <a id="resource-graph"></a>Resource graph | the [roots](#root) grouped into categories, with the links between them: the classes a class's members name in DWARF, and the files a file names |
| <a id="root"></a>Root | one of the 291 resource classes the reconstruction starts from: the classes that load the client's files |
| <a id="round-trip"></a>Round trip | a file loaded and saved again that comes out byte for byte the same |
| rTbl2 | the game's table resource template ([rTbl2](formats/rtbl2.md)) |
| <a id="stub"></a>Stub | a reconstructed method whose body is not recovered: it marks its place and does nothing |
| System | a `cSystem` singleton (`s*` classes) |
| Unit | a `cUnit` object on a move line (`u*` classes) |
| <a id="vtable-slot"></a>Vtable slot | an entry of a class's virtual function table, counted from 0: "vtable slot 21" is the 22nd entry, the function a call through a base-class pointer reaches. Plain "slot" on these pages is the game's own sense (an equipment or item position) |
| <a id="whole"></a>Whole | a class status: every file of the class loads, and saves back byte for byte ([round trip](#round-trip)); *partial* is any other state |
| XFramework | Capcom's application framework (`capdev200\XFramework`) on top of MT |
| XFS | MT's binary serialized-object format ([XFS](formats/xfs.md)) |
