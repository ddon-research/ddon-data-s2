# How it links

For C++ programmers who wonder how a program can link with a game of which some functions are missing, and which parts of a load are not the game's own. It assumes that you know static libraries and undefined symbols. [Use the load/save library](load-save-library.md#write-a-program-of-your-own) has the commands.

## The reconstruction is linked whole

A linker takes from a static library only the object files that something refers to. That is wrong here. A file of the game can name a class by its name or by a number made from the name, and the class registry finds the class for it. Nothing in the code refers to such a class, so the linker would leave it out and the load would fail.

The classes register themselves in the constructors of static objects. A program therefore links the whole library (`--whole-archive`). Every file's static objects are constructed at the start, as in the game, and the registry holds every class.

## What is missing becomes a trap

Whole linking also brings in every call to a function that the reconstruction lacks. The linker reports all of them as undefined symbols. Most belong to parts of the game that a load never reaches, so the build gives each a definition that is harmless until it is reached:

1. A trial link of the program fails and lists every undefined symbol.
2. `cmake/traps.cmake` writes one C++ file with a definition for each.
3. The real link takes that file with the rest.

| Missing symbol | Definition in its place |
| --- | --- |
| a function | a trap: it stops the program and names the function |
| a class's vtable | a table of such traps |
| any other object | storage filled with zeros |

An undefined symbol does not say whether it is a function. A symbol that some object file calls is one. For the others, the script looks into the game's own symbol tables, `data/functions.tsv` and `data/symbols.tsv`. A symbol in neither becomes a trap, and the build prints its name.

Three rules keep the traps honest:

- **A trap never hides a function that exists.** Only a symbol that the trial link could not find gets one, and no name is defined twice.
- **A symbol whose name begins with `ddon_` is never trapped.** It belongs to the library or to your program, so its absence is an error, and the build stops and names it.
- **A trap does not return.** The code is built without exceptions, so nothing can unwind out of the middle of a load. The process ends with the function's name.

A zeroed object is the weak point: reading one gives zeros and no message.

## A stub is not a trap

A stub is a function that the reconstruction declares and defines without its body. It has the right name and parameters, does nothing and returns an empty value. It reports that it was reached, and the load then ends as `stub reached` with the stub's name, however far it came. A trap stands for a function without even that much, and it stops the load at once.

Most stubs are weak symbols, so a full definition of the same function elsewhere takes a stub's place. A constructor's or destructor's stub often is not: write its body in place, since a second definition stops the link.

## The game's own `new` and `delete`

The game replaces the global `operator new` and `operator delete`. Its versions, in `src/MT/MtMemory.cpp`, ask the game's allocators for the memory. In a program on Windows or Linux they would run too early, because the host's C++ library allocates memory before those allocators exist.

On Windows and Linux the build therefore compiles `MtMemory.cpp`, so that an error in it shows, but leaves its object out of the library. The program keeps the host's `new` and `delete`, and a stand-in hands out the engine's memory ([below](#the-stand-ins)). An edit to `MtMemory.cpp` changes nothing in the program.

The two PS4 builds run nothing and keep the object.

## The stand-ins

A load asks the engine for services: memory, another resource, the drive that a path means. In the game, the start-up code builds them. The project does not run that code, so `library/src/engine/` supplies the few services that a load asks for:

| File | Stands in for | What it does |
| --- | --- | --- |
| `engine.cpp` | the engine's allocators (`MtMemory`, `MtString`) | hands out memory of the host, and starts the other files |
| `registry.cpp` | data of the class registry (`MtDTI`), the checksum table (`MtCRC`) and the pool of `MtPropertyList` | builds what the game's start-up builds |
| `resources.cpp` | the resource manager, `sResource` | answers a request for another resource: creates its class, runs that class's own `load` and counts its uses |
| `files.cpp` | `MtFile`'s lookup of a path's drive | decides by the path's prefix, as the game does |
| `archives.cpp` | the archive key; two classes that the PS4 build lacks; a writer of archives | supplies the PC client's public key, which the PS4 build never sets, keeps the files of the two classes as bytes and writes archives, for which the game has no code |
| `graphics.cpp` | the renderer, the shader manager and the scene (`sRender`, `sShader2`, `sScene`) | zeroed objects with the few members that a load reads |
| `managers.cpp` | `sArchiveManager`, `sAI`, `sScenario` and `sSound` | the same |
| `gui.cpp` | the interface manager, `sGUI`; four interface classes that the reconstruction lacks | the language, and the tables of the interface's classes |

Beside that folder, `extensions.h` holds a few classes that the PC client's files name and the PS4 build lacks. They are the project's own, not the game's. `sdk.cpp` holds the few functions of the PS4's SDK that the code calls. Its mutexes never wait, because one thread runs.

Two rules hold for a stand-in:

- **It reads no byte of a file.** The classes do that.
- **It never replaces a function that the reconstruction has.** A body in `src/` is a strong symbol, so a second definition stops the link.

For a change of yours this means that an edit in `src/` reaches the program, with two exceptions:

- **`MtMemory.cpp`,** whose object the program does not hold ([above](#the-games-own-new-and-delete)).
- **The virtual functions of the managers** in the table above. Their objects carry a function table of the library's own, so an edit to `sResource::create` in `src/` has no effect here.
