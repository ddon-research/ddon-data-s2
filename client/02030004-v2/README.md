# PC client 02030004, text dump through the client explorer

A text-only dump of the PC 2.3 client (`D:/DDON_02030004`, build 02030004), made on 2026-12-12 with the
client explorer's release CLI at explorer `main` d7683a5 (`ddon-client-explorer.exe`). It is the
third export into this folder: the resolved names now stand inline beside the fields they name, and
empty (`null`) fields are left out. It is for review: nothing here is committed yet.

## What is here

- One folder per archive, at the archive's path under `rom` without `.arc` (and `sa/DX9/...` for the
  shader archives), holding one JSON document per entry: `<entry path>.<ext>.json`, the explorer's
  `export --to json --enrich` document (the class, layout, build and data). Indented by one space
  per level; every list of plain numbers is on one line (`[1.0, 2.5, 3]`), each number written as
  the explorer wrote it.
- Many entries are byte-identical copies under other archives (the same effect, motion or
  parameter file shipped with each enemy or stage). Each copy is a relative symbolic link to the
  first copy by path, so the dump holds every document once: see "Copies as symbolic links" below.
- Beside each archive folder, `<archive>.arc.json`: the explorer's `extract` manifest (kind,
  version, entries with path, type id and quality), the one `pack` takes.
- `sa/DX9/{root,launcher}/sc/DX9/*.spkg.json`: the shader packages as schema documents, and beside
  them `.programs/` (`programs.json` with each program's constants and material table, and the
  `fxc /dumpbin` disassembly `.asm`) and `.hlsl/` (the decompiled HLSL and `hlsl.json`): the HLSL
  is the format the game's shaders are written in.
- `usershader/DDOShaderPackage.mfx.json` (the effect file, `rShader2`), `.tree.hlsl` and
  `.d3d9.hlsl` (every function from its statement tree), and `.programs/` (each pass stage's
  Direct3D 9 program, `programs.tsv`, `compiled.tsv`).
- `system/`: the loose files under `nativePC/system` (fonts' and help's textures, one model and
  material).
- Not here: the run logs (each batch's `extract` and `export` output, the shader commands' output,
  fxc's messages per program, and `batches.jsonl`). They stay in the export's work folder
  (`D:/ddon-dump-work/<run>/logs`) and are not part of the dump.
- Beside this folder: `02030004-v2-entries.tsv` (every archive entry: archive, entry, class,
  extension, size, result, reason), `02030004-v2-classes.tsv` (per class and extension: entries,
  bytes, exported, failed, not read) and `02030004-v2-failures.tsv` (each entry not exported, with
  the reason).

## The resolved names

`--enrich` resolves ids, enum values and flags from the client's own tables (items, messages,
stages, enemies, the enum and flag names the schema knows) and writes each name right after the
field it names, under the field's name with a suffix: `_name`, `_description`, `_text`,
`_area_name`, and `_names` for the flags set in a bit field. The raw value stays as it was. A
document with any names carries `"enriched": true` in its envelope. Fields whose value is empty
(`null`) are left out. From `base/etc/itemlist.ipa.json`:

```json
{
  "class": "rItemList",
  "layout": "pc",
  "build": "02030004",
  "enriched": true,
  "data": {
    "class": {
      "item_list": {
        "V58": {
          "items": [
            {
              "item_id": 34,
              "item_id_name": "Healing Potion",
              "item_id_description": "Recovers a portion of the user's health.",
              "name_id": 0,
              "name_id_text": "Healing Potion",
              "category2": 1,
              "price": 7,
              ...
              "flag": 5,
              "flag_names": [
                "FLAG_TYPE_SELL",
                "FLAG_TYPE_UNUSE_LOBBY"
              ],
              ...
              "category": 1,
              "category_name": "CATEGORY_USE_ITEM",
              ...
              "params": [
                {
                  "kind_type": 1,
                  "kind_type_name": "HP_RECOVER",
                  "param1": 200,
                  "param2": 0,
                  "param3": 0
                }
              ],
              "vs_enemy": []
            },
```

A value the client's tables do not name is written raw with no name beside it; the export log
lists it on an `unnamed` line (`*.export.log`, in the run logs kept outside the dump).

## Counts

- 319,558 archive entries in 18,918 archives (the explorer's `find` index over `nativePC`).
- 317,563 exported as documents, 1,168 nested `ARCS` archives kept as their id-list manifest,
  827 not read, 0 failed: the exporter reported no finding.
- Not read: 827 nested `ARCS` archives (resource-id lists, 80 to 300 bytes) for which no manifest
  was written. The 3 `rLinkageEnemy` entries (`obj/em/*/le/*.lae`), which the 2.3 client lists
  only by the class hash `0x53dec7d3`, are read by that hash (LINKAGE-ENEMY-S2-1).
- 1,965,066 names resolved beside their values; 3,470 values the client's tables do not name
  (the `unnamed` lines in the export logs).
- 342,252 files, 3.35 GiB on disk: 114,555 files and 227,697 symbolic links. Expanded, the
  documents are 7.45 GiB with the one-space indent (before the run logs, fxc's messages and the
  WGSL translations were taken out: 9.84 GiB with two spaces, 21.88 GiB before the numeric arrays
  were elided). The largest kinds on disk: `.sbc.json` (collision, 0.86 GiB),
  `.nav.json` (0.41 GiB), `.lmt.json` (motions, 0.36 GiB), `.efl.json` (effects, 0.32 GiB).

### Copies as symbolic links

227,697 files (4.09 GiB) are byte-identical to another file of the dump: the same effect list,
motion, collision or parameter file shipped in every enemy's or stage's archive (an effect list
such as `l_cm001_54.efl.json` sits in each of the `EM*` archives; `t_cm00_00.ean.json` 1,269
times). Of each group of identical files, the first by path (`/`-separated, in byte order) is
kept as a file and every other copy is a relative symbolic link to it, such as
`EM/EM010101/effect/efl/cm/cm000/l_cm001_54.efl.json` → `../../../../../EM010100/effect/efl/cm/cm000/l_cm001_54.efl.json`.
Every path of the index still holds its document; reading it through the link gives the same
bytes. The README and the `.tsv` tables are never links, and empty files stay files.
The largest savings: `.efl.json` 13,621 links (0.98 GiB), `.sbc.json` 824 (0.53 GiB), `.lmt.json`
869 (0.53 GiB), `.pen.json` 303 (0.28 GiB), `.mod.json` 9,172 (0.21 GiB).

Git keeps a symbolic link as a link (mode `120000`) holding its target path. To check the links
out as links on Windows, turn on Developer Mode (Settings > System > For developers) and clone with
`git clone -c core.symlinks=true …`; without it, Git for Windows checks each link out as a small
text file holding its target. To have plain files instead, run `dump-compact expand <this folder>`
after cloning, with links or without: it replaces each link, and each text file holding a link's
target, with a copy of the file it names (7.45 GiB in all). `dump-compact` is
`specs/039-season2-server/research/scripts/client-dump-2/dump-compact/` in the reconstructor
repository (`cargo build --release`).

### Shaders

| Input | Programs | Decompiled to HLSL | fxc compiles back instruction-identical |
| --- | --- | --- | --- |
| `root.spkg` | 3,104 (1,692 vs, 1,412 ps) | 3,104 | 140 (2,964 differ, most in `def` constants' operands) |
| `launcher.spkg` | 36 (12 vs, 24 ps) | 36 | 13 (23 differ) |

`DDOShaderPackage.mfx`: 1,815 functions written as HLSL in both dialects, 0 refused; 496 pass
stages give 300 distinct programs, 0 refused; fxc compiles 144 of the 300 (the rest fail on
semantics the effect names that shader model 3 refuses, such as `ScreenPosition` and
`UV_Primary`; fxc's messages stay with the run logs), 15 instruction-identical to a package program.
"Differs" is the explorer's own compare of the recompiled program with the original; it is not a
refusal, the HLSL is written either way.

## Commands

```
ddon-client-explorer find --client D:/DDON_02030004/nativePC/rom
ddon-client-explorer extract <archive or folder> <work>          # per batch, into D:/ddon-dump-work
ddon-client-explorer export --to json --enrich D:/DDON_02030004/nativePC/rom --out <staging> <work>
ddon-client-explorer shader extract --disasm --fxc <fxc> --client D:/DDON_02030004/nativePC -o <pkg>.programs <pkg>.spkg
ddon-client-explorer shader hlsl --fxc <fxc> -o <pkg>.hlsl <pkg>.spkg
ddon-client-explorer export --to json --enrich D:/DDON_02030004/nativePC/rom --out usershader D:/DDON_02030004/nativePC/usershader
ddon-client-explorer shader source --dialect tree|d3d9 -o DDOShaderPackage.mfx.<dialect>.hlsl DDOShaderPackage.mfx
ddon-client-explorer shader programs --fxc <fxc> --package root.spkg -o DDOShaderPackage.mfx.programs DDOShaderPackage.mfx
ddon-client-explorer export --to json --enrich D:/DDON_02030004/nativePC/rom --out system D:/DDON_02030004/nativePC/system
dump-compact rewrite <export> <this folder>
dump-compact verify <export> <this folder> 200
dump-compact rewrite <this folder> <copy>                        # CLIENT-DUMP-4: the one-space indent
dump-compact dedup <copy>                                        # copies as relative symbolic links
dump-compact verify <this folder> <copy> 0                       # every document, every link
```

`<fxc>` is the Windows 10 SDK's `10.0.22621.0/x64/fxc.exe`. The batches: one per archive under `EM`
and `om`, one per folder under `stage`, one per other top-level folder, one per top-level archive,
and `sa`; 2,603 batches, eight at a time, 798 s. The driver writes every command's log and fxc's
messages to the work folder's `logs/`, never into the dump. The driver, the shader script and the index script
are in the reconstructor repository under
`specs/039-season2-server/research/scripts/client-dump-1/`, `client-dump-3/` and `client-dump-4/`.

## What this dump leaves out

To stay small, this dump leaves out the bulk binary and numeric data. A document with anything
elided or omitted can't be imported or packed back as it is; for the whole data, run the extraction
yourself as [Extract the full client](https://ddon-research.github.io/ddon-data-s2/how-to/extract-the-full-client/)
describes (`docs/how-to/extract-the-full-client.md` in the ddon-data-s2 repository).

- **Bulk numeric arrays:** an array of 256 or more elements, where every element is a number or a
  small number-only structure (an object or array of at most 16 numbers, nested or not), is
  replaced by a marker object:

  ```json
  {"elided": "numeric array", "count": 445, "item_shape": "object x,y,z,attribute", "sha256": "e672…"}
  ```

  `count` is the array's length; `item_shape` is `number`, `array <length>`, `object <keys in
  order>` or `mixed` when the elements differ; `sha256` is the SHA-256 of the array's compact JSON
  (no spaces, numbers as written, keys in order). 11,414 arrays in 22 kinds of document, 203,784,691
  numbers; the most in `.sbc` collision (4,437: triangles, vertices, leaves), `.gmd` messages
  (2,144), `.gpl` (2,054), `.dwm` (1,417), `.grs` grass (430), `.nav` navmesh (305), `.lmt`
  motions (190), `.swm` (182) and `.gui` (132). An array whose elements carry a resolved name is
  not number-only and stays whole. Every other value (headers, counts, ids, names, parameters, the
  resolved names, short arrays) is whole. The post-processing step is
  `specs/039-season2-server/research/scripts/client-dump-2/dump-compact/` in the reconstructor
  repository (`dump-compact rewrite <in> <out>`, then `verify <in> <out> <sample>`).
- **Pixels:** every texture's `.pixels` sidecar (81,934 files, 40.1 GB) is deleted; the texture's
  document (header, formats, level lengths) stays and still names the sidecar file.
- **Inline binary blobs:** a JSON string of 1,024 or more base64 characters (vertex and index
  buffers, sound samples, other raw byte fields) is replaced by
  `"omitted:base64:<bytes>-bytes:sha256-of-text:<first 16 hex digits>"`: 172,552 blobs in 105,407
  documents, 5.87 GB of decoded bytes. The documents are therefore not importable as they are; a
  fresh `export` of the entry gives the full one.
- **Shader program binaries:** the `.vso`/`.pso` token streams and fxc's `.o` objects are deleted;
  `programs.json` still lists their file names, and the `.asm` disassembly is kept.
- **Raw entries:** nothing of the archives' bytes is copied; the entries the schema does not read
  are listed in `02030004-v2-failures.tsv` instead.
- Not dumped: `nativePC/sound` and `movie` (stream audio and video, no schema documents).

## How it differs from the old dump (`../02030004`)

- The old dump has about 11,400 JSON files for the classes its extractor read; this one has a
  document for 317,563 of the 319,558 entries, every class in the index (293 of 293).
- Documents carry the explorer's envelope (class, layout, build) and the resolved names inline
  beside their fields, as the old extractor did, instead of the old extractor's format; field names
  are the schema's.
- The manifests (`<archive>.arc.json`) are the explorer's, which `pack` reads back.
- The indexes are TSV with an export result per entry, instead of the old CSVs (`02030004.csv`
  with hash, compressed size and offset; `-headers.csv` with the first bytes); the
  `_gmd.csv` and `-layout-npc-location.csv` tables have no counterpart yet.
