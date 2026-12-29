# Change a function

For C++ programmers who want to change a function of the game and learn what the change does. You need a finished build ([Build the project](building.md)) and, for the check in step 4, the PC client's files ([Get the game's files](load-save-library.md#get-the-games-files)). The commands run in the project's folder, in MSYS2's CLANG64 shell. On Linux the preset is `linux`.

## 1. Find the function

[`data/functions.tsv`](../data/functions.tsv) has one line for each function of the game's executable: the mangled name, the address, the size in bytes, the state and the file under `src/`, separated by tabs. Search it by class, by name or by address:

```sh
grep rStageList data/functions.tsv | c++filt
grep -w 0x6c2940 data/functions.tsv
```

`c++filt` turns the mangled names into C++ ones. The two searches show `rStageList::load` as:

```text
rStageList::load(MtStream&)      0x6c2940  499  proven  DD_ONLINE/prog/rStageList.cpp
_ZN10rStageList4loadER8MtStream  0x6c2940  499  proven  DD_ONLINE/prog/rStageList.cpp
```

In PowerShell, `Select-String rStageList data/functions.tsv` does the search.

| State | What the project has of the function |
| --- | --- |
| `proven` | a body that was compiled with the compiler release that built the game, compared with the game's machine code and found equivalent |
| `written` | a body that is not proven |
| `stub` | a definition without its body, which reports that it was reached |
| `missing` | nothing, although the debug information describes the function |
| `no-debug-info` | nothing but the name, the address and the size |

A `proven` line without a file is code that the compiler writes itself, such as a deleting destructor or the start-up code of a file's static objects.

A function that the game's compiler inlined everywhere has no address and no line here. Its declaration is in the class's header; add the body to the class's `.cpp`.

The table describes the project as published. Your changes do not alter it: a stub that you have written stays a `stub` there.

## 2. Read its code

A member function stands in the `.cpp` that the table names. An inline function and a template stand in the header, after their class. Comments in the class give each member's offset and each virtual function's slot in the vtable.

| Mark | Meaning |
| --- | --- |
| `DDON_STUB("Q::f")` | the first line of a stub: the reconstruction lacks this function's body |
| `__attribute__((weak))` | stands on most stubs, so that a full definition elsewhere takes the stub's place |
| `// Approximate from the ELF` | the body was derived from the machine code by rule, and it is not proven (for a constructor or destructor: not in every variant). Some bodies that are not proven carry no mark, so the table's state decides |
| `// unproven` | an inline body that no comparison covers |
| `// workaround` | an odd form that the comparison with the machine code needs |
| a file `<name>.placed.cpp` | functions, mostly constructors, kept apart so that the compiler calls them as the game does and does not inline them |
| a file `<name>.mirror.cpp` | the server's side of the network packets, written as the inverse of the client's functions: never the game's code |
| a file `<name>.instances.cpp` | the functions that the game's compiler made from a template |
| a file `<name>.shared.cpp` | no functions: only the constants that a source file of the game builds at the start |
| the folder `src/generated/` | files whose folder in the game's sources the debug information does not give |

## 3. Change it

1. Edit the body.
   - **In a stub,** remove the `DDON_STUB` line, and `__attribute__((weak))` where it stands.
   - **In a class,** keep the members, their order and the virtual functions as they are. The game's files and every other function rely on the layout, and `tests/layout.cpp` stops the build when the size of a checked class changes.
   - **For a source file of your own,** add its path to `cmake/Sources.cmake`.
2. Let the compiler read it:

   ```sh
   cmake --workflow --preset windows-check
   ```

   The first run reads every file, in about 2 to 3 minutes. A later run reads only what changed, in seconds.

A change in a `.cpp` rebuilds that file and links again, in about 20 seconds. A change in a header rebuilds every file that includes it: a few for `rStageList.h`, nearly all for `MT/MtObject.h`.

## 4. See what it changes

The check loads files of the game, saves them where their class can and compares each result with a recorded one. It sees a change to a class's `load` or `save` and to everything those two call.

1. Name the PC client's `rom` folder and run the workflow:

   ```sh
   export DDON_ROM=/c/Games/DDON/nativePC/rom
   cmake --workflow --preset windows
   ```

2. Read the lines before the end. With the version check in `rStageList::load` turned around, they are:

   ```text
     CHANGED rStageList base/scr/stage_list.slt: was round-trip, now refused (load returned false)
   Game files: 1 of 575 files CHANGED
   ```

3. Before you rely on a change, check every file and not only the few of each class. It takes a few minutes:

   ```sh
   cmake --build --preset windows --target check-all-files
   ```

If the change is meant to give other results, `cmake --build --preset windows --target record-game-files` writes the recorded results again, in `tests/files.tsv` and `tests/classes.tsv`. Compare both with their earlier version before you keep them.

No check covers a function that no load or save reaches. Call it from [a program of your own](load-save-library.md#write-a-program-of-your-own). Nothing here runs a change inside the original game.

## 5. Compare it with the game's machine code

The project has no command that proves a function again. You can compare one function by hand if you have the game's executable (`DDOORBIS.elf` of build 02020005) and Orbis SDK 2.500, whose compiler built the game.

1. Compile the function's file with the options that the comparison used:

   ```sh
   sdk='/c/SCE/ORBIS SDKs/2.500'
   export SCE_ORBIS_SDK_DIR="$sdk"
   "$sdk/host_tools/bin/orbis-clang++.exe" -O3 -g -std=gnu++11 -ffunction-sections -w \
     -c src/DD_ONLINE/prog/rStageList.cpp -o rStageList.o
   ```

2. Compare the size with the table's. `1f3` is hexadecimal for 499:

   ```sh
   "$sdk/host_tools/bin/orbis-nm.exe" -S rStageList.o | grep rStageList4load
   ```

   ```text
   0000000000000000 00000000000001f3 T _ZN10rStageList4loadER8MtStream
   ```

3. Write both versions of the machine code out. The part of the `.o` is `.text.` and the function's mangled name. The stop address is the function's address plus its size:

   ```sh
   "$sdk/host_tools/bin/orbis-objdump.exe" -d -j .text._ZN10rStageList4loadER8MtStream rStageList.o > here.txt
   "$sdk/host_tools/bin/orbis-objdump.exe" -d --start-address=0x6c2940 --stop-address=0x6c2b33 DDOORBIS.elf > game.txt
   ```

4. Read them side by side. The linker filled in the game's addresses, so the targets of calls and the addresses of data differ, and a `mov` that loads an address may be a `lea` in the game. Any other difference comes from the C++.

Do this with the unchanged function first. A few `proven` functions have another length than the game's even unchanged. What your change did is only what differs beyond that.

Set `SCE_ORBIS_SDK_DIR` back to SDK 12.000 before you build the `ps4` preset again.

## 6. Keep your change

An update of the project replaces everything in this folder but the README, the licence, `docs/` and the editors' settings. Keep a change as a commit of your own or as a patch, and apply it again after an update.
