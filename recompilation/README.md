# DDON reconstruction

C++ source code of Dragon's Dogma Online, reconstructed from the PS4 client of season 2 (build 02020005) and its debug information. It builds three things: a static library of the game's code, a second library that loads and saves the game's resource files with it, and `load-resource`, a small program over both. It is for C++ programmers who want to read the game's code, load its files, or change a function and see what the change does.

The reconstruction is not complete. A function is *proven* when its C++, compiled with the compiler release that built the game, does the same as the game's machine code. Nearly all of the game's small functions are proven, and most of the large ones are not ([How complete it is](#how-complete-it-is)).

It is not the game. Nothing here starts the client, draws a picture or talks to a server, and no file of the game is included. The PS4 builds end at the library: nothing here runs a change inside the original game.

## Quick start on Windows

Install [MSYS2](https://www.msys2.org), open its CLANG64 shell and run:

```sh
pacman -S --needed git mingw-w64-clang-x86_64-{clang,lld,zlib,cmake,ninja}
git clone --depth 1 --filter=blob:none --sparse https://github.com/ddon-research/ddon-data-s2.git
git -C ddon-data-s2 sparse-checkout set recompilation
cd ddon-data-s2/recompilation
cmake --workflow --preset windows
```

The clone fetches this folder without the rest of the repository: about 200 MB in place of 6.9 GB. The build compiles about 2,200 files, takes about 3 to 5 minutes on a 16-core desktop and needs another 300 MB. Its last line is:

```text
Game files: NOT RUN, DDON_ROM does not name the client's rom folder
```

That is a success: the build is complete, and the check over the game's files waits for the files. [Build the project](docs/building.md) covers Linux, WSL and the two PS4 toolchains.

## Load a file of the game

You need the PC client of season 2, build 02030004, with its archives unpacked. The [client explorer](https://github.com/ddon-research/ddon-client-explorer/releases/latest), a separate program to download, unpacks them ([how](docs/load-save-library.md#get-the-games-files)). Name the client's `rom` folder, then load the list of stages and save it again:

```sh
export DDON_ROM=/c/Games/DDON/nativePC/rom
build/windows/samples/load-resource/load-resource "$DDON_ROM/base/scr/stage_list.slt" --save stage_list.slt
```

```text
rStageList C:/Games/DDON/nativePC/rom/base/scr/stage_list.slt: ok, read 6319 of 6319 bytes
save: ok, 6319 bytes to stage_list.slt: round trip ok
```

The class `rStageList` read the whole file with its own `load`, and its own `save` wrote the same bytes back.

## Change a function

`rStageList::load` refuses a file of any version but its own. Turn that check around in `src/DD_ONLINE/prog/rStageList.cpp`:

```diff
-    if (ver != DATA_VERSION) {
+    if (ver == DATA_VERSION) {
```

Run `cmake --workflow --preset windows` again, with `DDON_ROM` still set. After about 20 seconds the check fails and names the file that the class refuses:

```text
  CHANGED rStageList base/scr/stage_list.slt: was round-trip, now refused (load returned false)
```

Put the line back, and the workflow passes. [Change a function](docs/changing-a-function.md) begins at a function's name or address and ends at the question whether your C++ still gives the game's machine code.

## How complete it is

<!-- numbers: begin -->

| The game's 115,740 functions | Functions |
| --- | ---: |
| Proven: a body, equivalent to the game's machine code | 77,631 |
| Written: a body that is not proven | 154 |
| Stub: a definition without its body | 3,069 |
| Missing: no definition | 838 |
| Without debug information: no source | 34,048 |

| The PC client's 245,908 resource files, with this project's library | Files |
| --- | ---: |
| Load, and save back to the same bytes | 58,022 |
| Load; their class has no save | 47,978 |
| Load, and save to other bytes | 1,436 |
| Refused by the game's own load | 0 |
| Do not load: the reconstruction lacks something | 438 |
| Archives, whose inner files this check does not load | 16,923 |
| In the PC client's 32-bit layout, which the library does not read | 121,111 |

The same files in a test run that first translates the 32-bit ones into the PS4's layout: 245,509 of 245,909 load whole. 65,575 of them save back to the same bytes through their class's own save, 185,696 through a save written after its load.

<!-- numbers: end -->

In the line above, a file can count in both ways of saving. The states of the first table mean:

- **Proven** does not mean original: the C++ is not the game's own source, and nothing here shows the function in a running game.
- **A written function** has a body that may differ from the game in what it does.
- **A stub** compiles, does nothing and reports that it was reached, so `load-resource` can name it. **A missing function** has no definition here: a program that reaches one stops and names it.
- **Debug information** gives a function's class, parameters and types. Without it, only the name, the address and the size are known.

[`data/functions.tsv`](data/functions.tsv) says for each function which of these it is.

The first table counts a licensed library too, the web browser that opens inside the game, which was left out of the work. It has 1,282 of the 81,692 functions with debug information. The other 80,410 are the game's own, its engine included:

| The game's own functions | Functions | Proven | Not proven | Proven share of their machine code |
| --- | ---: | ---: | ---: | ---: |
| under 2 KB | 78,913 | 77,071 | 1,842 | 89.8 % |
| 2 KB and more | 1,497 | 486 | 1,011 | 30.7 % |
| all | 80,410 | 77,557 | 2,853 | 71.2 % |

The project rests at this state. There is no date for more and no promise of any. Fork it and take it wherever you like; changes are not merged back.

## What does not work

- **Files in the PC client's 32-bit layout.** They are about half of the PC client's files, with every texture, model, material and collision mesh among them. The PS4's code does not read that layout, and the library does not convert it. `load-resource` says so and stops:

  ```text
  rTexture <file>: in a format of the PC client's own (32-bit texture offsets), which the game's PS4 code does not read and this library does not convert
  ```

  An archive with such a file inside loads, with an empty object in that file's place.

- **Files that reach a missing function,** all navigation meshes (`rNavigationMesh`) among them. The program stops and names the function. When a file inside an archive reaches one, only the Linux build goes on without that file.
- **Some saves.** Most classes have no `save` of their own, and a few, `rObjCollision` first, write other bytes than they read.

## The folder

| Path | What it holds |
| --- | --- |
| [`src/`](src) | the reconstruction, in the game's own source folders; `src/generated/` holds the files whose folder is not known |
| [`library/`](library) | the load/save library; its interface is `include/ddon/resource.h` |
| [`samples/load-resource/`](samples/load-resource) | the program used above |
| [`tests/`](tests) | the check of the classes' sizes and the check over the game's files |
| [`host/`](host) | what Linux, Windows and OpenOrbis need in place of the PS4 SDK's headers |
| [`cmake/`](cmake), `CMakePresets.json` | the build, with one file for each platform in `cmake/platforms/` |
| [`data/`](data) | tables of the game's functions and symbols, where each source file came from (`files.json`), the numbers above (`progress.json`) and, for the authors, which run wrote the project (`provenance.json`) |
| [`scripts/`](scripts) | the Linux build from Windows, through WSL |

Three more pages: [Use the load/save library](docs/load-save-library.md) from a program of your own, [How it links](docs/how-it-links.md) while functions are missing, and [Port it](docs/porting.md) to another platform or compiler.

## Licence

MIT, in [`LICENSE`](../LICENSE) at the top of the repository.
