# Glossary

Terms these pages use, in alphabetical order.

| Term | Meaning |
| --- | --- |
| ARCC, ARCS | the encrypted archive and the id-list archive ([Archive](formats/archive.md)) |
| Area | an `sArea` scene: the title, the lobby, a field; the game's top-level mode |
| Bundle | the reconstructor's output for one run: the `.h` and `.cpp` files with their sidecars; `recompilation/src/` is exported from one |
| CU | a compile unit: one `.cpp` file as DWARF records it |
| DTI | `MtDTI`, MT's run-time type record; its 32-bit id names a class in files ([Concepts](../explanation/architecture/concepts.md#the-type-registry-mtdti)) |
| DWARF | the debug information in the PS4 ELF: the evidence for every class, member and offset |
| Ext class | a game class that extends a framework system, named with `Ext` (`sSoundExt` extends `sSound`) |
| Extension | the file type a resource class returns from `getExt` |
| Harness | the reconstructor's host program that runs the reconstructed `load` and `save` over the game's files; its results test the reconstruction, not the game |
| Harness-verified | a reconstructed body that loads and round-trips the game's files on the harness but is not proven equivalent to the ELF's code |
| Inferred | a statement drawn from names or structure, not from a declaration or a proven body; these pages mark each one |
| Move line | one of `sUnit`'s 64 lists of units, stepped in order each frame |
| MT | Capcom's base library (`capdev200\MT`): objects, types, memory, streams, maths |
| PC client | Dragon's Dogma Online for Windows, build 02030004: the source of the files on disk |
| Property | a field an `MtObject` lists through `createProperty`, which the serializer and the debug UI use |
| PS4 client | Dragon's Dogma Online for PS4, build 02020005: the ELF these pages describe |
| Resource | an object of a `cResource` subclass: one loaded file |
| Root | one of the 291 resource classes the reconstruction starts from |
| rTbl2 | the game's table resource template ([rTbl2](formats/rtbl2.md)) |
| Stub | a reconstructed method whose body is not recovered: it marks its place and does nothing |
| System | a `cSystem` singleton (`s*` classes) |
| Unit | a `cUnit` object on a move line (`u*` classes) |
| XFramework | Capcom's application framework (`capdev200\XFramework`) on top of MT |
| XFS | MT's binary serialized-object format ([XFS](formats/xfs.md)) |
