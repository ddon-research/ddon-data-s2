# Port it

For C++ programmers who want to judge what another platform or another compiler would take. It assumes that the project builds for you on one of its platforms ([Build the project](building.md)). It is an estimate and no promise: beyond the four presets, nothing below has been built.

## What the code takes for granted

The sources follow the PS4's data model, and the game's files and vtables depend on it.

| Assumption | PS4 | Linux x86-64 | Windows, MSYS2 | Android arm64 |
| --- | --- | --- | --- | --- |
| `long` | 8 bytes | 8 | 4: mended by a header | 8 |
| `wchar_t` | 2 bytes | 4: mended by an option | 2 | 4 |
| `char` | signed | signed | signed | unsigned |
| C++ ABI | Itanium | Itanium | Itanium | Itanium |
| processor | x86-64 | x86-64 | x86-64 | arm64 |

The C++ ABI decides where a derived class's members begin and how names are mangled. Dozens of files in `src/` name a symbol by its mangled Itanium name.

## How each platform meets it

- **Linux:** the option `-fshort-wchar` gives `wchar_t` 2 bytes. `host/host-libc.h` renames the C library's thread types while its headers are read, because the game declares types of the same names. `host/host-stl.h` gives the containers over the engine's allocator the PS4's layout.
- **Windows:** MSYS2's clang64 keeps the Itanium C++ ABI. `host/windows-lp64.h` spells the game's own `long` as an 8-byte type after the system's headers are read, and `library/src/zlib-lp64.cpp` copies zlib's stream between the two layouts.
- **PS4:** the Orbis SDK's compiler needs nothing. With OpenOrbis, clang builds for the same target over that toolchain's headers, and `host/openorbis-libc.h` does what the Linux headers do.

On Linux, Windows and OpenOrbis, `host/sdk/` replaces the few headers of the PS4 SDK that the sources include.

## Add a platform

1. Write `cmake/platforms/<name>.cmake`. The files beside it show the settings: the compiler, `DDON_PLATFORM`, `DDON_TARGET`, `DDON_COMPILE_OPTIONS`, `DDON_FORCED_HEADERS`, `DDON_SYSTEM_INCLUDES` and `DDON_RUNS_HERE`, which says whether programs run on the computer that builds them.
2. Add the presets to `CMakePresets.json`, with the names that the other platforms have: configure, build, test and workflow.
3. Compile `tests/layout.cpp` first, with `cmake --build --preset <name> --target layout`. It holds the size of each checked class to the game's with `static_assert`, so it fails while the data model is wrong.
4. Run `cmake --workflow --preset <name>-check`, whose last lines name every file that does not compile.
5. Where programs run, set `DDON_ROM` and run the whole workflow. Linux and Windows give the same results for the game's files, and a port should too. On such a platform `CMakeLists.txt` leaves `src/MT/MtMemory.cpp` out of the library ([why](how-it-links.md#the-games-own-new-and-delete)).

## Android

The x86-64 target differs from Linux in the C library and the C++ library:

- a forced header for its C library, as `host/host-libc.h` is for Linux's;
- the containers' layout over libc++, which `host/host-containers.h` has for Windows and OpenOrbis;
- `-fshort-wchar`, as on Linux.

The arm64 target needs these too, and more:

- `-fsigned-char`, since `char` is unsigned there;
- another form of the SSE code in about a dozen source files, `MT/MtMath.h` among them;
- a rule in `cmake/traps.cmake` for arm64's call relocations. The script knows only x86-64's, by which it tells a missing function from a missing object.

The programs would run on the device and not on the computer that builds them, so `load-resource` and the check over the game's files need a way to run there.

## Another compiler

- **GCC on Linux** looks near. GCC 16.2 read `tests/layout.cpp` and 23 of the sources with the Linux headers and options and reported no error (2026-12-25). No whole build was tried. The platform files pass clang's `--target`, which GCC does not know.
- **An older clang** was not tried on Linux or Windows. The Orbis SDK 12.000's compiler, a clang 18, builds the library.
- **Microsoft's C++ ABI** is the wrong goal. Its classes have other layouts, which would compile without a message, and the mangled names in the sources would not match. MSYS2's clang builds Windows programs without it.
