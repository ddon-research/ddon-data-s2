# Use the load/save library

For C++ programmers who want to load and save the game's resource files, with the `load-resource` program or from a program of their own. You need a finished Windows or Linux build ([Build the project](building.md)) and files of the game.

The library opens a file as the engine's stream, creates the file's class through the game's class registry and calls that class's own `load`. The reconstructed code interprets the file. The library saves only what a class's own `save` writes, so a file whose class has none can be loaded and not saved.

## Get the game's files

The files come from the PC client of season 2, build 02030004. The file `dlinfo/versionlist` in the client's folder holds that number. Most of the files lie inside `.arc` archives.

1. Get the [client explorer](https://github.com/ddon-research/ddon-client-explorer#readme), a separate program that reads the archives. There is no download yet: build it with Rust as its README says, and call it by its path, `target/release/ddon-client-explorer.exe`.
2. Unpack the archives beside themselves, so that `base.arc` gives the folder `base`:

   ```sh
   rom=/c/Games/DDON/nativePC/rom
   ddon-client-explorer/target/release/ddon-client-explorer.exe extract "$rom" "$rom"
   ```

   The folder then takes about 80 GB, the archives included.
3. Check that `base/scr/stage_list.slt` stands in the `rom` folder.

Keep the archives there. With `--data`, the library looks for the files that a file asks for in the nearest folder that has an archive of the same name beside it.

## Load a file

```sh
build/windows/samples/load-resource/load-resource "$rom/base/scr/stage_list.slt" --save stage_list.slt
```

On Linux the program is `build/linux/samples/load-resource/load-resource`. The WSL script's last line names its own.

```text
load-resource <file> [--class <class>] [--save <out>] [--data <rom>]
              [--game-path <path>] [--inner in-place|placeholder|isolate]
              [--verbose]
load-resource --list <file of paths> [--results] [--data <rom>] [--inner ...]
load-resource --classes
```

| Option | Effect |
| --- | --- |
| `--class <class>` | the class that reads the file, in place of the one that the file's extension names |
| `--save <out>` | saves with the class's own `save` into `<out>` and compares the bytes with the file's |
| `--data <rom>` | the client's `rom` folder, where the other files that a file asks for are found. Without it the load can still end `ok`, with each of them listed as `no file` |
| `--game-path <path>` | the file's path in the game, in place of the one taken from its folder |
| `--inner <way>` | what becomes of the files inside a file ([below](#files-inside-files)) |
| `--list <file>` | loads every file that `<file>` names, one path a line |
| `--results` | prints one line a file: its result, the reason and the path, separated by tabs |
| `--classes` | lists each class with its extension |
| `--verbose` | also names the stubs that the library's own start reaches |

| Exit code | Meaning |
| ---: | --- |
| 0 | the load took the whole file, and a save, if you asked for one, gave the same bytes back |
| 1 | the file cannot be opened, is in the PC client's format or did not load whole; or, with `--save`, the class has no save or the saved bytes differ |
| 2 | the command line is wrong or asks for what only Linux can do, or no class has the file's extension |
| 3 | the load or save reached a function that the reconstruction lacks; the message names it, and the inner file that was being loaded |
| 4 | the load or save crashed |

Three messages point at the file and not at the program:

- **`in a format of the PC client's own`:** the file is in the PC client's 32-bit layout. The library cannot load it.
- **`and asked for more: the file is cut short, or its load reads it wrongly`:** the load read to the end and wanted more.
- **`no class has this extension`:** the library offers no class for this kind of file.

## Files inside files

An archive holds other files, and many files name others that they need. The game loads those with the outer one. An inner file in the PC client's 32-bit layout is never loaded: the outer file gets an empty object in its place and goes on. For every other inner file, `--inner` chooses what the library does:

| Way | What happens to an inner file | Where |
| --- | --- | --- |
| `isolate` | It is first loaded in a process of its own. If that fails, the outer file gets an empty object in its place and goes on | Linux, the default there |
| `in-place` | It is loaded in the same process. If it reaches a stub, the outer load ends as `stub reached`; a missing function or a crash ends the program | Windows, the default there; Linux |
| `placeholder` | It is not loaded. The outer file gets an empty object | both |

An archive needs its inner files loaded to be read to its end, so with `placeholder` it ends as `not whole`. The output lists each inner file with what became of it; `placeholder` means that the outer file got an empty object. Two of the lines for `base.arc`:

```text
rArchive <rom>/base.arc: ok, read 365616 of 365616 bytes
  inner rTexture fade\NullWhite: placeholder: in a format of the PC client's own (32-bit texture offsets), which the game's PS4 code does not read and this library does not convert
  inner rStatusGainTable obj\pl\pl000000\param\etc\ability_gain_table: loaded
```

## Check the game's files

With `DDON_ROM` set to the `rom` folder, the workflow loads a few files of each class and holds the results to `tests/files.tsv`. The target `check-all-files` loads every file and holds the counts of each class to `tests/classes.tsv`. Both can also run alone, after a build:

```sh
export DDON_ROM=/c/Games/DDON/nativePC/rom
ctest --preset windows
cmake --build --preset windows --target check-all-files
```

| Result in the tables | Meaning |
| --- | --- |
| `round-trip` | loads, and the class's own `save` gives the same bytes back |
| `loads` | loads; the class has no `save` that can run here |
| `saves-other-bytes` | loads, and its `save` writes other bytes |
| `refused` | the game's own `load` refuses the file |
| `not-opened` | an archive with files inside, which this check does not load |
| `pc-format` | in the PC client's 32-bit layout |
| `gap` | the load reaches a function that the reconstruction lacks, reads the file wrongly or crashes |

The first four must stay as recorded. A file that moves from one of the last three to a result that loads counts as better and does not fail the check.

## Write a program of your own

The interface is [`library/include/ddon/resource.h`](../library/include/ddon/resource.h). This program prints the stages of a stage list:

```cpp
#include <cstdio>
#include <utility>

#include "ddon/resource.h"
#include "rStageList.h"  // after the standard headers

int main(int argc, char** argv) {
    if (argc != 2) {
        return 2;
    }
    ddon::LoadOptions options;
    ddon::LoadResult result = ddon::load_file("rStageList", argv[1], options);
    if (result.status != ddon::Status::ok) {
        std::fprintf(stderr, "%s\n", ddon::status_name(result.status));
        return 1;
    }
    auto* stages = static_cast<rStageList*>(result.resource.get());
    for (u32 i = 0; i < stages->getNum(); ++i) {
        const rStageList::Info* stage = stages->getInfo(i);
        std::printf("stage %u, type %u\n", stage->mStageNo, stage->mType);
    }
    ddon::destroy(std::move(result.resource));
}
```

1. Save it as `samples/stages/main.cpp`.
2. Write `samples/stages/CMakeLists.txt`:

   ```cmake
   add_library(stages_objects OBJECT main.cpp)
   target_link_libraries(stages_objects PRIVATE ddon_resource)
   target_include_directories(stages_objects SYSTEM PRIVATE
     ${PROJECT_SOURCE_DIR}/src/DD_ONLINE/prog)
   ddon_add_trap_linked_executable(stages
     OBJECTS stages_objects ddon_resource
     LIBRARIES ${DDON_RESOURCE_LIBRARIES}
     LINK_OPTIONS ${DDON_RESOURCE_LINK_OPTIONS})
   ```

3. Add `add_subdirectory(samples/stages)` after the line `add_subdirectory(samples/load-resource)` in the project's `CMakeLists.txt`, and run the workflow. The program is `build/<preset>/samples/stages/stages`.

A program is a sample inside this project's build, as here; nothing else has been tried.

Five rules hold for such a program:

- **Include the standard headers first,** then the game's. The game's headers declare some names of the PS4's C library that would clash with the system's.
- **Load one file at a time.** The library has one state for the whole process and no locks.
- **Use an object only when the status is `ok`.** After any other status the object is already destroyed.
- **Check that a function exists before you call it.** A header declares functions that the project lacks. A call to one builds, and ends the program when it runs. `build/<preset>/samples/<name>/<name>-traps.cpp` lists them.
- **Expect the process to end** when a load, a save or your own code reaches a function that the reconstruction lacks. The default handler prints what was reached and ends with exit code 3. `ddon::set_trap_handler` sets another, which takes a `const ddon::Trap&` and must not return. `ddon::trap_text` gives the sentence for it.

[How it links](how-it-links.md) explains `ddon_add_trap_linked_executable`.
