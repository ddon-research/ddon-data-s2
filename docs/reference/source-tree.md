# Source tree

The client's source tree as its [DWARF](glossary.md#dwarf) records it, and where each part sits in this repository's reconstruction under [`recompilation/src/`](/recompilation/src/). Counts are compile units (CUs) in the PS4 [ELF](glossary.md#elf), build 02020005: 2,305 in all. Each CU's `DW_AT_comp_dir` and `DW_AT_name` give its place; the build root was `D:\publishDDO_PS4_02_02_Master\DDO_02_02\`. These are the build machine's paths as the compile units record them, Windows paths with backslashes; they are not paths in this repository, so the table's first column keeps that spelling and its last column links the folder of the reconstruction that holds each tree.

!!! warning "Partial"
    The reconstruction under [`recompilation/src/`](/recompilation/src/) holds nearly every class of the game's own trees; a third-party tree may hold declarations and [stubs](glossary.md#stub) only.

## Trees

| Tree (under the build root) | CUs | Holds | In [`recompilation/src/`](/recompilation/src/) |
| --- | --- | --- | --- |
| `DD_ONLINE\prog` | 1,601 | the game | [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |
| `DD_ONLINE\prog`'s subfolders | 31 | the web browser front (`Browser`), the patch downloader (`HttpPatchDL`), the [packet](glossary.md#packet) definitions (`Protocol`) | [`DD_ONLINE/prog/`](/recompilation/src/DD_ONLINE/prog/) |
| `capdev200\XFramework` | 512 | Capcom's application framework | [`XFramework/`](/recompilation/src/XFramework/) |
| `capdev200\MT` | 99 | [MT](glossary.md#mt), the base library | [`MT/`](/recompilation/src/MT/) |
| `DD_ONLINE\middleware\snj_browser_ps3\sdk\wave\target\win32` | 61 | the embedded browser SDK, in C | [`DD_ONLINE/middleware/snj_browser_ps3/sdk/wave/target/win32/`](/recompilation/src/DD_ONLINE/middleware/snj_browser_ps3/sdk/wave/target/win32/): declared, with a body for 57 of the 782 functions defined there; the rest are stubs, and more are missing |
| `capdev200\Middleware\Camellia` | 1 | the Camellia cipher (`cCamellia.cpp`) | [`Middleware/Camellia/`](/recompilation/src/Middleware/Camellia/): reconstructed but for the key schedule and the encryption and decryption of a block, which are stubs |

zlib is linked in and its headers are reached from `rArchive`; the reconstruction keeps them under `ZLIB/`. `generated/` holds files the reconstruction derives rather than reads from a header.

## Folders under `DD_ONLINE/prog`

| Folder | CUs | Holds |
| --- | --- | --- |
| [`.`](/recompilation/src/DD_ONLINE/prog/) (the folder itself) | 1,601 | the game's classes, one CU per class |
| [`HttpPatchDL/…`](/recompilation/src/DD_ONLINE/prog/HttpPatchDL/) | 23 | the patch client: `httpPatch*`, `sha256`, `diffPatcher`, a download manager, small platform helpers |
| [`Browser/`](/recompilation/src/DD_ONLINE/prog/Browser/) | 4 | `cBrowser*`, the game's side of the embedded browser |
| [`Protocol/LoginSession/`](/recompilation/src/DD_ONLINE/prog/Protocol/LoginSession/) | 2 | `C2L.cpp`, `L2C.cpp`: the login server's packets |
| [`Protocol/UserSession/`](/recompilation/src/DD_ONLINE/prog/Protocol/UserSession/) | 2 | `C2S.cpp`, `S2C.cpp`: the game server's packets |

## File names

A CU is named for its class, and the class's first letter tells its kind ([Frameworks and their boundary](../explanation/architecture/frameworks.md#name-prefixes)). The game's CUs by prefix:

| Prefix | Kind | CUs in `DD_ONLINE` |
| --- | --- | --- |
| `u` | units | 382 |
| `c` | plain classes | 357 |
| `r` | resources | 269 |
| `t` | tools and debug tasks | 173 |
| `n` | namespaces (enemy behaviours and others) | 162 |
| `cp` | components | 140 |
| `s` | systems | 94 |
| `a` | area scenes (the game's modes, such as the title and a stage) | 20 |
| other | helpers, the patch client's files and the packet files | 35 |

XFramework's: 161 `c`, 99 `n`, 99 `u`, 85 `r`, 67 `s`, 1 `cp`. MT's 99 all begin with `Mt`.

## Where to find a class

The reconstruction keeps the original folder of each class: a class the build tree declared in `capdev200\XFramework\cResource.h` is in [`recompilation/src/XFramework/cResource.h`](/recompilation/src/XFramework/cResource.h). [Find a class](../how-to/find-a-class.md) gives the steps.
