# Extract the full client

Turn your own copy of the [PC client](../reference/glossary.md#pc-client) into text documents, with nothing left out: every entry the [client explorer](https://ddon-research.github.io/ddon-client-explorer/) reads as a JSON document, its textures' pixels, its shaders' programs and their decompiled HLSL. The published dump omits some of this to stay small (its `README.md` lists what); this page gives you the whole of it.

You need:

- the PC client of season 2, build 02030004 (its `nativePC` folder);
- the explorer's command-line program, `ddon-client-explorer.exe`, from its [latest release](https://github.com/ddon-research/ddon-client-explorer/releases/latest). It carries the PC client's archive key, so you supply none. Its [commands](https://ddon-research.github.io/ddon-client-explorer/manual/reference/commands/) page lists every option used below;
- for the shaders, the Windows 10 SDK's `fxc.exe` (`10.0.22621.0/x64/fxc.exe`);
- about 70 GB free for the result, and room beside it for the extracted entries while you work.

The commands are PowerShell. They write `ddon-client-explorer`: run them from the folder that holds the program, or put that folder on your `PATH`.

1. **Name your folders.** `$N` is the client's `nativePC`, `$W` a work folder for the extracted entries, `$T` the folder the documents go to:

    ```powershell
    $N = "C:\Games\DDON\nativePC"
    $W = "D:\ddon-work"
    $T = "D:\ddon-client-text"
    $FXC = "C:\Program Files (x86)\Windows Kits\10\bin\10.0.22621.0\x64\fxc.exe"
    ```

2. **Extract the archives.** `extract` takes an archive or a folder of them and writes each entry at its path inside the archive, with the archive's [manifest](https://ddon-research.github.io/ddon-client-explorer/reference/glossary/#manifest) beside it:

    ```powershell
    ddon-client-explorer extract "$N\rom" "$W\rom"
    ddon-client-explorer extract "$N\sa" "$W\sa"
    ```

3. **Export every entry as a document.** `export --to json --enrich` writes one JSON document per entry it reads, with names, messages and ids resolved from the client's own tables (the `rom` folder it is given), each name written right after the field it names (`item_id`, then `item_id_name`):

    ```powershell
    ddon-client-explorer export --to json --enrich "$N\rom" --out "$T" "$W\rom"
    ddon-client-explorer export --to json --enrich "$N\rom" --out "$T\system" "$N\system"
    ddon-client-explorer export --to json --enrich "$N\rom" --out "$T\usershader" "$N\usershader"
    ```

    A texture's document comes with its pixels in a `.pixels` file beside it.

4. **Decompile the shaders.** For each shader package, the programs with their disassembly and the decompiled HLSL, the format the game's shaders are written in. `shader hlsl` writes fxc's messages for each program beside its `.hlsl` as `.err`; move them to the work folder with the logs, since they describe the run, not the shader:

    ```powershell
    foreach ($pkg in "root", "launcher") {
        $spkg = "$W\sa\DX9\$pkg\sc\DX9\$pkg.spkg"
        $out = "$T\sa\DX9\$pkg\sc\DX9\$pkg.spkg"
        ddon-client-explorer shader extract --disasm --fxc $FXC --client $N -o "$out.programs" $spkg
        ddon-client-explorer shader hlsl --fxc $FXC -o "$out.hlsl" $spkg
        New-Item -ItemType Directory -Force "$W\logs\fxc\$pkg" | Out-Null
        Move-Item "$out.hlsl\*.err" "$W\logs\fxc\$pkg"
    }
    ```

    Then the effect file, as HLSL in both dialects and as compiled programs:

    ```powershell
    $mfx = "$N\usershader\DDOShaderPackage.mfx"
    ddon-client-explorer shader source --dialect tree -o "$T\usershader\DDOShaderPackage.mfx.tree.hlsl" $mfx
    ddon-client-explorer shader source --dialect d3d9 -o "$T\usershader\DDOShaderPackage.mfx.d3d9.hlsl" $mfx
    ddon-client-explorer shader programs --fxc $FXC --package "$W\sa\DX9\root\sc\DX9\root.spkg" -o "$T\usershader\DDOShaderPackage.mfx.programs" $mfx
    New-Item -ItemType Directory -Force "$W\logs\fxc\mfx" | Out-Null
    Move-Item "$T\usershader\DDOShaderPackage.mfx.programs\*.err" "$W\logs\fxc\mfx"
    ```

    To keep a command's output, redirect it into the same folder (`*> "$W\logs\<name>.log"`): the logs belong to the run, and `$T` holds the game's data only.

5. **Remove the extracted entries** once the exports are done: `Remove-Item -Recurse "$W\rom", "$W\sa"`. Keep `$W\logs` as long as you want the run's record.

The result is about 342,000 documents and other files and about 70 GB:

- 22 GB of documents, with the numeric arrays that the published dump leaves out;
- about 8 GB for the inline byte fields that the published dump cuts (5.9 GB of bytes, written as base64);
- 40 GB of pixels.

Unlike in the published dump, every document is whole, so `import` and `pack` can read it back.

To save time, run the commands for parts of the client side by side: one per archive under `EM` and `om`, one per folder under `stage`, one per other top-level folder and one per top-level archive. Eight at a time took about 11 minutes on a 16-core machine.

## If you use the published dump instead

The published dump keeps each document once: a file that is byte-identical to another (about 228,000 of them, mostly effect lists, motions and parameter files that every enemy's or stage's archive ships) is a relative [symbolic link](https://git-scm.com/docs/git-config#Documentation/git-config.txt-coresymlinks) to the first copy. On Windows, Git checks those out as links only when you can create them and ask for them:

1. Turn on Developer Mode (Settings > System > For developers), which lets you create symbolic links without administrator rights.
2. Clone with links on: `git clone -c core.symlinks=true https://github.com/ddon-research/ddon-data-s2.git`.

If you can't, clone as usual, save this script in a file named `expand` in the repository's folder and run `python expand` there. It turns every link, and every small text file that Git wrote in place of one, into a copy of the file it names. The dump then takes 7.45 GiB in place of 3.35 GiB.

```python
import os, shutil, subprocess

listed = subprocess.run(["git", "ls-files", "-s", "-z", "client/02030004-v2"],
                        capture_output=True, check=True).stdout.decode("utf-8")
for entry in listed.split("\0"):
    if entry.startswith("120000 "):               # a link in the repository
        path = entry.split("\t", 1)[1]
        if os.path.islink(path):
            target = os.readlink(path)
            os.remove(path)
        elif os.path.getsize(path) < 1024:
            with open(path, encoding="utf-8") as file:
                target = file.read()              # Git wrote the link's target here
        else:
            continue
        source = os.path.join(os.path.dirname(path), target)
        if os.path.isfile(source):
            shutil.copyfile(source, path)
```
