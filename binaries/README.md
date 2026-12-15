# Season 2 PC static dumps

Choose `PC_02030004` (March) or `PC_02030010` (May) by the resource version
in `dlinfo/versionlist`. Each contains `pe-dumps/game` and `pe-dumps/boot`.
Both installations ship the same pair of launcher binaries. Their tables live
once in `PC_Launchers/pe-dumps` under the executable stems. The two underscores
in `__ddo_launcher` identify the backup launcher.

Start with `references.tsv` in the chosen image folder. Each row links a string or imported API
to the address that references it and the IDA functions that own that address.
For example, the 2.3 launcher stores its startup URL at VA `0xd437b8`. IDA found two
references, at `0x432b03` and `0x432b29` in function `0x432ae0`. In the file
the URL starts at offset `0x9437b8`.

The two boot helpers have different hashes and PDB paths despite
sharing a Windows file version. Counts below describe the analysis images.

| Local folder | Windows file version | Import slots | IDA functions | Switches | Undecoded rows |
| --- | --- | ---: | ---: | ---: | ---: |
| `PC_02030004/pe-dumps/game` | 2.3.0.0 | 734 | 127,870 | 3,543 | 19 |
| `PC_02030004/pe-dumps/boot` | 1.0.0.1 | 188 | 6,800 | 13 | 16 |
| `PC_02030010/pe-dumps/game` | 2.3.5.0 | 728 | 128,058 | 3,544 | 24 |
| `PC_02030010/pe-dumps/boot` | 1.0.0.1 | 188 | 6,748 | 21 | 14 |
| `PC_Launchers/pe-dumps/__ddo_launcher` | 2.2.0.0 | 660 | 41,482 | 1,579 | 21 |
| `PC_Launchers/pe-dumps/ddo_launcher` | 2.3.0.0 | 660 | 41,546 | 1,582 | 21 |

## Search locally

From this directory in PowerShell, use ripgrep for plain tables. The last example
uses the local MSYS2 Zstandard executable to stream a compressed table.

```powershell
rg -F 'startup-server' PC_Launchers/pe-dumps/ddo_launcher/references.tsv
rg -i 'exe_version|versionlist|CreateProcess' PC_02030010/pe-dumps/game/references.tsv
rg -F 'BROWSER' PC_Launchers/pe-dumps/ddo_launcher/analysis/resources.tsv
& 'C:/msys64/usr/bin/zstd.exe' -dcq PC_Launchers/pe-dumps/ddo_launcher/ida/instructions.tsv.zst | rg '^0x432b(03|29)\b'
```

Every `.zst` table uses Zstandard level 22. The plain `references.tsv` files
remain searchable without decompression. TSV files have a header, UTF-8 text
and LF line endings. Backslashes, tabs, line
breaks and NUL in text are escaped. VA means preferred virtual address. Subtract
`optional.ImageBase` in `headers.json` for the RVA. For a file-backed byte use
`file_offset + (RVA - section.rva)` from `analysis/sections.tsv`.
Several images contain two sections called `.text`. Use the section index and range.

## Which evidence to use

* **Game** — `analysis/` describes the expanded PE used for IDA.
  `projection.json` retains the source EXE hash, entry candidates,
  version sites, masked gaps and rewritten spans with their source addresses.
  Its addresses are decimal. Check these mappings before interpreting a runtime
  fault using an IDA address. The projected May image includes a synthetic
  `.overlap` section. See [why the images differ](../docs/explanation/pc-client-analysis.md).
* **Launcher** — `analysis/` describes the saved original-URL PE. The playable
  launcher uses a different section layout. The local playtest URL is a separate edit.
* **Boot** — `analysis/` describes the matching unpacked helper. See [boot coverage](#boot-coverage).
* **IDA** — `ida/` uses the analysis image. All six exports use read-only
  copies of saved databases with automatic analysis disabled.
  Function bounds, names, inferred types and references can be incomplete.
  Unlike the [PS4 evidence](../docs/explanation/pc-binaries.md), these PE files
  have no DWARF compilation units, source lines or inline chains. The COFF symbol
  counts are zero. A PDB path identifies a build artifact and supplies no PDB contents.

## Boot coverage

The installed helpers are protected. IDA found only 29 March and 23 May functions
on disk because the loader replaces 91 bytes at the entry before returning there.
The restored code reaches C runtime startup indirectly. Three live samples per
build confirmed the handoff. The unpacked PE starts there and exposes both import
arrays (97 and 91 slots). Use the [boot capture commands](../tools/unpack-pc/README.md#launchers-and-boot)
to reproduce it. Keep the signed EXE for play. `sources.json` ties the unpacked
PE and its saved database to the original EXE hash.

| Build | On-disk entry → loader | Captured entry | IDA instruction heads | Data references in `references.tsv` |
| --- | --- | --- | ---: | ---: |
| March | `0x46c720` → `0x69fe00` | `0x46c72a` | 265,627 | 600 |
| May | `0x46c8b6` → `0x694c00` | `0x46c8c0` | 265,384 | 631 |

Search the string list directly when IDA misses an owner or reference. For
example, the active `ddo_launcher.exe` string is at `0x47c4bc` in March and
`0x47c344` in May. The one-underscore staged and two-underscore backup names
precede it. These names corroborate the [observed file operations](../tools/unpack-pc/README.md#how-boot-launcher-and-game-fit-together).

```powershell
& 'C:/msys64/usr/bin/zstd.exe' -dcq PC_02030010/pe-dumps/boot/ida/strings.tsv.zst | rg -F 'ddo_launcher.exe'
```

## Instruction review

Across the two games and two launchers, `ida/decode-review.tsv` lists 289 original disagreements, including IDA's
text, function owner, fall-through flag and incoming code and data references.
The exporter keeps one row per IDA item. For example, IDA renders `9b df e0`
as `fstsw ax`. The two strict iced-x86 decodes are `wait | fnstsw ax`.
The exporter accepts the pair only when it consumes exactly the whole item.
The register column describes the x87 operation. The review matched all 204
pairs to IDA's waiting forms, comprising 120 FSTSW, 76 FSTCW and 8 FSAVE.

The other 85 rows retain `?` in the instruction table. The classes indicate
where to look before treating any of them as executable code.

| Class | Rows | Evidence |
| --- | ---: | --- |
| `gap-candidate` | 37 | Between function chunks at most 16 bytes apart. IDA has no incoming code reference from outside that gap. |
| `pointer-table-candidate` | 3 | Aligned words in launcher `.rdata` with nine consecutive values pointing to 16-byte-aligned addresses in `.text`. |
| `resource-section` | 2 | Both launchers point to the same offset `0x11c2f4` in the identical `DDOSHADERPACKAGE_MFX` resource. These are shader data. |
| `data-reference` | 2 | IDA records a data reference and no incoming code edge or fall-through. |
| `unresolved` | 41 | Insufficient evidence to assign a different instruction boundary or data type. |

Across all 85, only two addresses have an IDA function owner. In March,
`0x72f4c5` is inside a short function at `0x72f4c2` with no known callers,
immediately after a return. In May, the jump at `0x4bece7` lands at `0x4becf0`,
skipping the isolated `f0` byte at `0x4becef`. Neither observation alone proves
a runtime fault. The export preserves the IDA boundaries and original bytes.

The unpacked boot helpers add 67 disagreements. The same rule resolves 37
waiting forms (27 FSTSW and 10 FSTCW). The other 30 retain `?`, including
three `gap-candidate` rows and 27 `unresolved` rows. Across all six images
241 of 356 disagreements are resolved and 115 remain for review.

## File guide

| Files under each build | Contents and limits |
| --- | --- |
| `sources.json` | Input paths relative to the recovery folder, byte lengths and SHA-256, including the saved database where available. |
| `references.tsv` | Data references to exact import slot or PE string starts. Shared function entries are comma-separated. A blank owner means the site is outside the exported chunks. Interior pointers and computed references may be absent. |
| `analysis/headers.json`, `sections.tsv` | DOS, COFF and optional headers, data directory hashes, parser warnings, section layout, permissions and raw hashes. Security directory offsets are file offsets. |
| `analysis/debug.json`, `version.json` | CodeView GUID, age, original PDB path and Windows version strings. All six rebuilt images retain stale debug file offsets. Use the RVA-mapped payload. |
| `analysis/imports.tsv`, `exports.tsv` | Per-descriptor slot addresses, DLLs, names, ordinals and exported symbols. Repeated slots in separate import arrays are intentional. |
| `analysis/resources.tsv`, `manifest-*.xml` | Resource names, languages, locations, byte counts and hashes, plus the embedded Windows application manifest. ARC and shader payloads stay in the PE. |
| `analysis/relocations.tsv.zst` | Each HIGHLOW slot and stored 32-bit value. ABSOLUTE padding is omitted. A blank value means no file-backed word was available. |
| `analysis/strings.tsv.zst`, `rtti.tsv` | Printable ASCII and UTF-16LE ASCII runs of at least four characters per raw section. Also tries NUL-delimited UTF-8 and CP932 Japanese candidates in data sections. A question mark flags an inferred encoding. RTTI rows match decorated type-name patterns. Both scans can include false positives. |
| `ida/functions.tsv.zst`, `chunks.tsv.zst` | Entry, name, flags, stack frame, saved registers and argument sizes in bytes, no-return flag, available type, half-open chunk ranges and hashes. |
| `ida/names.tsv.zst`, `strings.tsv.zst` | IDA name list with available demanglings, including named vtables, and IDA's string list. Use the PE scan for Japanese messages. |
| `ida/xrefs.tsv.zst`, `switches.jsonl` | Code and data references from defined heads, excluding ordinary fall-through. Type is the IDA xref number. Direct calls to functions marked no-return have their own flag. Switch records give tables, default, targets and case values where IDA recovered them. |
| `ida/instructions.tsv.zst`, `summary.json` | Bytes at IDA code heads, iced-x86 Intel syntax and register access, including implicit accesses. Invalid decodes or length disagreements retain their bytes and show `?`. The summary gives counts, IDA version, entry VA and input hash. |

## Regenerate and verify

Use the [managed uv project](../tools/unpack-pc/README.md) with Python 3.14
and IDA 9.5 idalib configured. Close the selected databases before exporting.
Choose `02030004`, `02030010` or `Launchers`. Each set has its own manifest.
The exporter reads analysis PEs, saved databases and any game projection
indexes offline. It verifies the set before publishing and refuses an existing
`pe-dumps` folder. The repository includes all three sets. To check a checkout,
skip the export command. To regenerate, point `$out` at a separate directory.

```powershell
Set-Location D:/ddon-data-s2/tools/unpack-pc
$recovery = 'D:/research/DDON-binaries/IDA9.5/PC_DDON_2.3_recovery_2026-12-15'
$out = 'D:/ddon-data-s2/binaries'
$build = 'Launchers'
uv run --locked unpack-pc tools export $recovery --build $build --out $out
uv run --locked unpack-pc tools verify "$out/PC_$build/pe-dumps"
```

`tools.json` records the environment and compression level. `manifest.jsonl` lists each payload's
relative path, size, SHA-256 and data row count for TSV or JSONL. Verification
checks the exact file set, hashes and row counts offline. It assumes a trusted
manifest. Input hashes are checked during generation. For this set,
LLVM 23.1.7 `llvm-readobj --coff-basereloc --coff-imports` independently agreed
on all 1,519,260 HIGHLOW locations in order and the import counts for the six
analysis images.

| Folder | Payloads | Bytes | SHA-256 of `manifest.jsonl` |
| --- | ---: | ---: | --- |
| `PC_02030004` | 46 | 52,614,514 | `03e9e687a0a644644068236a42b4a0e26baabf1912848af1b75e3e9099caf189` |
| `PC_02030010` | 46 | 52,575,730 | `d3756465f89609041fc69ab8176ec75776296949c0492aad2445deb6e2b462b3` |
| `PC_Launchers` | 45 | 44,222,054 | `f12cfce13efbf8cec74569324772dc5cdb6c40090ed01d2f3541299c1a663d6f` |

Changes to a saved database or the analysis environment may change later exports.
