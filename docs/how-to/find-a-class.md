# Find a class

Find where a client class is declared, what it derives from, and whether its methods have reconstructed bodies. You need a checkout of this repository and `rg` (ripgrep).

1. **Find the declaration.** Search the reconstruction's headers for the class head:

    ```sh
    rg -n "^class rTbl2Base\b[^;]*$" recompilation/src
    ```

    The file is named for the class and sits in its original tree: [`recompilation/src/DD_ONLINE/prog/rTbl2.h`](/recompilation/src/DD_ONLINE/prog/rTbl2.h) here ([Source tree](../reference/source-tree.md)). A nested class is declared inside its outer class: search for `class MtSerializer\b` to find `MtSerializer::HEADER`.

2. **Read its base and layout.** The head line gives the bases (`class rTbl2Base : public cResource`). Each member carries its offset as a comment (`// offset: 0x70`) and each virtual its [vtable slot](../reference/glossary.md#vtable-slot) (`// vtable slot 11`); both come from [DWARF](../reference/glossary.md#dwarf).

3. **Find a method's body.** Search the `.cpp` beside the header for the qualified name:

    ```sh
    rg -n "rArchive::load\(" recompilation/src/XFramework/rArchive.cpp
    ```

    A body that holds `DDON_STUB("…")` and nothing else is a [stub](../reference/glossary.md#stub): its code is not recovered. A body whose first line is `// Approximate from the ELF` is [approximate](../reference/glossary.md#approximate-body): derived by rule from the machine code, not proven equal to it. A body without a mark is not always proven: [`recompilation/data/functions.tsv`](/recompilation/data/functions.tsv) gives each function's state by its name and its address. An inline method's body is at the end of the header.

4. **Find the classes that derive from it.** Search for the class as a base:

    ```sh
    rg -n "public rTbl2<" recompilation/src/DD_ONLINE/prog
    ```

If the search finds nothing, look for the name in `recompilation/data/functions.tsv`. A function without debug information has a line there and no class in the sources.
