# Build the project

For C++ programmers who want the library on Windows, Linux or the PS4, and the `load-resource` program on the first two. You need git, CMake 3.25 or newer, Ninja and the compiler named under your platform. Every command below runs in the project's folder, `recompilation`, unless it says otherwise.

## Get this folder alone

The repository checks out as about 497,000 files and 6.9 GB, most of it data of the game as text. These commands fetch the project and the few files at the top of the repository, about 200 MB, in about 3 minutes:

```sh
git clone --depth 1 --filter=blob:none --sparse https://github.com/ddon-research/ddon-data-s2.git
git -C ddon-data-s2 sparse-checkout set recompilation
cd ddon-data-s2/recompilation
```

The path to the folder may hold spaces.

## Choose a platform

| Platform | Preset | Builds on | Compiler | Result |
| --- | --- | --- | --- | --- |
| Windows x86-64 | `windows` | Windows | MSYS2's clang64 | the library, the load/save library, `load-resource`, the tests |
| Linux x86-64 | `linux` | Linux, or Windows through WSL | clang | the same |
| PS4 | `ps4` | Windows | the Orbis SDK's | the library, the check of the classes' sizes |
| PS4 | `openorbis` | Windows; not tried on Linux | clang, with the OpenOrbis toolchain's headers | the same as `ps4` |

One command configures, builds and, where the programs run, tests:

```sh
cmake --workflow --preset <preset>
```

It writes into `build/<preset>`. A second run compiles only what changed. `cmake --workflow --preset <preset>-check` has the compiler read every file and write no code, which is the quicker check after an edit: about 2 to 3 minutes the first time, then seconds.

To limit the parallel jobs, set `CMAKE_BUILD_PARALLEL_LEVEL`, for example to 8.

If the configure step fails, read the first `CMake Error`. Those after it follow from it.

### Windows

1. Install [MSYS2](https://www.msys2.org) and open its CLANG64 shell.
2. Install the tools:

   ```sh
   pacman -S --needed git mingw-w64-clang-x86_64-{clang,lld,zlib,cmake,ninja}
   ```

3. Build:

   ```sh
   cmake --workflow --preset windows
   ```

PowerShell and Git Bash work too, with CMake and Ninja on `PATH`. The preset looks for the compiler in `C:/msys64`. `DDON_MSYS2` names another MSYS2 folder, and `DDON_CXX` names another `clang++`. zlib comes from the compiler's own folder. The programs start without MSYS2 on `PATH`.

### Linux

1. Install the tools. On Ubuntu:

   ```sh
   sudo apt install git cmake ninja-build clang zlib1g-dev
   ```

   On Arch Linux:

   ```sh
   sudo pacman -S --needed git cmake ninja clang zlib
   ```

2. Build:

   ```sh
   cmake --workflow --preset linux
   ```

If your `clang++` is older than the tested one, `DDON_CXX` names another, for example `DDON_CXX=clang++-23`.

### Linux from Windows, through WSL

Install the Linux tools in the WSL distribution. Then, in Git Bash or an MSYS2 shell on Windows:

```sh
bash scripts/build-wsl.sh
```

The sources stay where they are. The build goes to WSL's own file system, where it is faster: the first line names its folder, and the last line names the finished `load-resource`. `bash scripts/build-wsl.sh check` only reads the files, and `bash scripts/build-wsl.sh clean` removes the build folder. `DDON_WSL_DISTRO` names a distribution other than WSL's default. `CMAKE_BUILD_PARALLEL_LEVEL` and `DDON_CXX`, set in that shell, hold in WSL too; there, `DDON_CXX` is the compiler's name in WSL.

### PS4 with the Orbis SDK

Set `SCE_ORBIS_SDK_DIR` to the folder of SDK 12.000 and build, in Git Bash or an MSYS2 shell:

```sh
export SCE_ORBIS_SDK_DIR='C:\SCE\ORBIS SDKs\12.000'
cmake --workflow --preset ps4
```

In PowerShell, the first line is `$env:SCE_ORBIS_SDK_DIR = "C:\SCE\ORBIS SDKs\12.000"`.

### PS4 with OpenOrbis

This route needs no Orbis SDK. The compiler is the same clang as for Windows.

1. Download `toolchain-llvm-18.tar.gz` from the [OpenOrbis v0.5.4 release](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/releases/tag/v0.5.4) and extract it. A git clone of OpenOrbis lacks the C and C++ headers.
2. Name the `OpenOrbis/PS4Toolchain` folder inside it and build:

   ```sh
   export OO_PS4_TOOLCHAIN=C:/tools/OpenOrbis/PS4Toolchain
   cmake --workflow --preset openorbis
   ```

## Tested versions, time and disk

Measured on 2026-12-25 on a 16-core desktop (Ryzen 9 9950X3D, 32 threads) that did other work beside it. Other releases of clang were not tried, and neither was Ubuntu.

| Preset | Compiler | CMake | Whole build | Build folder |
| --- | --- | --- | ---: | ---: |
| `windows` | clang 23.1.8 from MSYS2 | 3.29, 4.5 | 3 to 5 min | 280 MB |
| `linux`, in WSL through the script | clang 23.1.7 on Arch Linux | 4.5 | 6 to 9 min | 340 MB |
| `ps4` | the Orbis SDK 12.000's (clang 18) | 3.29 | 3 to 4 min | 220 MB |
| `openorbis` | clang 23.1.8 from MSYS2, OpenOrbis v0.5.4 | 3.29 | about 3 min | 210 MB |

In WSL, `cmake --workflow --preset linux` with the build folder on the Windows drive took about 15 minutes with 8 jobs. Use the script there.

## Read the end of the output

On Windows and Linux, the workflow ends with a line on the game's files:

| Line | Meaning |
| --- | --- |
| `Game files: NOT RUN, ...` | the build is complete; no files of the game were named |
| `Game files: <n> files as recorded` | the build is complete, and every file gave its recorded result |
| `Game files: <m> of <n> files CHANGED`, then the test's failure | a class loads or saves differently; the lines above name each file |

CTest's own summary counts a check that did not run as a success. [Use the load/save library](load-save-library.md#check-the-games-files) explains the check.

A PS4 build runs nothing. It ends when the library is linked, and prints no line of its own. The library is `build/<preset>/libddon_reconstruction.a`.

## When a file does not compile

The build goes on with the other files. One list at its end names every file that failed, of `src/`, `library/`, `samples/` and `tests/`, each with its first error:

```text
  Units that do not compile (1):

    src/DD_ONLINE/prog/rStageList.cpp:50:21: error: use of undeclared identifier 'nArrayInfos'; did you mean 'nArrayInfo'?
```

After a mistake in a header that many files include, thousands of errors stand above the list. Read the list first.

- **If you can mend the file,** do so and run the workflow again. It compiles only what is left.
- **If you want the library without it,** configure with the option below and build. It leaves out files of `src/` only. Each function of the file is then missing from the library, and a program that reaches one stops and names it.

  ```sh
  cmake --preset windows -DDDON_LEAVE_OUT_FAILED_UNITS=ON
  cmake --build --preset windows
  ```

  The option stays on for this build folder until you configure with `OFF`.

Compiler warnings are off for `src/`, whose texts have the form that the game's machine code needs. They are on for `library/`, `samples/` and `tests/`.

## Set up an editor

The build writes `build/<preset>/compile_commands.json`. An editor that uses clangd finds every flag there when clangd starts with that folder. In MSYS2, clangd is in the package `mingw-w64-clang-x86_64-clang-tools-extra`.

```sh
clangd --compile-commands-dir=build/windows
```
