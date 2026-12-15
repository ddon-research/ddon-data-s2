# DDON PC recovery with uv

The PS4 debug information and reconstructed C++ describe Season 2.2. The Windows
binaries let us run Seasons 1.1 and 2.3 and check the launcher, login and resource loaders
against real client files. [Why keep the PC binaries?](../../docs/explanation/pc-binaries.md)
explains where each build is useful and which conclusions need a playtest.

Run `unpack-pc` from PowerShell in `D:\ddon-data-s2\tools\unpack-pc`.

| Start with | Command | Keep |
| --- | --- | --- |
| Original game, benchmark or launcher | `dump` | The verified runnable `.exe`. It still needs its assets. |
| Original `ddo_boot.exe` | `dump` | Analysis-only `ddo_boot.pe`. Continue directly to `ida`. |
| Verified runnable | `analyze` | Static `.pe` with a matching `.pe.json` for projected 2.3 games. **Never launch this PE.** |
| Static image | `ida` | New `.pe.i64` and `.pe.report.json`. Projected 2.3 games and launchers also receive a targeted `.pe.review.csv`. |

Already have `playtest\DDO.exe`? Start at `analyze`. Already have a
`.expanded.pe` or launcher `.unpacked.pe`? Start at `ida`. If a database exists,
open it directly or use [review](#check-every-saved-function). **No command edits an existing database.**
For a suspected defect, [compare the two files](../../docs/how-to/check-a-pc-client-fault.md)
and [check what IDA inferred](../../docs/explanation/pc-client-analysis.md).

## Setup and game example

Use 64-bit Windows, NTFS and uv. The project pins Python 3.14 and locks its Python
dependencies. `ida`, `tools review` and `tools export` require an installed, licensed IDA 9.5
with idalib configured. Game and launcher review also require the x86 Hex-Rays
decompiler. If loading fails, check `$env:IDADIR` and run
`uv run --locked python -I -c "import idapro"` in this directory.

```powershell
Set-Location D:\ddon-data-s2\tools\unpack-pc
uv sync --locked
uv run --locked unpack-pc --help

$version = '02030004'  # March. Use 02030010 for May.
$game = "D:\DDON_$version"
$work = "D:\DDON-work\$version"
New-Item -ItemType Directory -Force $work | Out-Null
$client = "$work\DDO.exe"
$view = "$work\$version.expanded.pe"

uv run --locked unpack-pc dump "$game\DDO.exe" --out $client --elevate
if ($LASTEXITCODE) { throw 'Dump failed' }
uv run --locked unpack-pc analyze $client --out $view
if ($LASTEXITCODE) { throw 'Analysis failed' }
uv run --locked unpack-pc ida $view
```

Keep executables and IDA databases outside the checkout and installation. Create the destination directory
first and choose unused filenames. `uv run --locked` also syncs the project on demand.
From elsewhere, use `uv run --project D:\ddon-data-s2\tools\unpack-pc --locked unpack-pc …`.

## Standalone benchmark

The local benchmark recovery folder (`D:/research/DDON-binaries/IDA9.5/PC_DDON_Benchmark`)
contains the verified Windows executable in `playtest` and `Benchmark.pe.i64` for IDA.
Start the executable in `playtest` for a normal run. The benchmark has no launcher,
`dlinfo/versionlist`, login or server requirement. Its Windows file version is `1.0.0.0`.

To reproduce the files, run the following from the uv project in a fresh work folder.
The installed name uses a curly apostrophe. Let PowerShell read the name from disk.

```powershell
$game = 'D:\DDON_Benchmark'
$work = 'D:\DDON-work\Benchmark'
$original = Get-ChildItem -LiteralPath $game -File -Filter '*.exe'
$stage = "$work\playtest"
$exe = Join-Path $stage $original.Name
New-Item -ItemType Directory -Path $work -ErrorAction Stop | Out-Null
uv run --locked unpack-pc dump $original.FullName --out "$work\rebuilt.exe" --elevate
if ($LASTEXITCODE) { throw 'Benchmark capture failed' }
uv run --locked unpack-pc tools stage $game $stage --exe "$work\rebuilt.exe"
if ($LASTEXITCODE) { throw 'Staging failed' }
uv run --locked unpack-pc analyze $exe --out "$work\Benchmark.pe"
if ($LASTEXITCODE) { throw 'Benchmark analysis failed' }
uv run --locked unpack-pc ida "$work\Benchmark.pe"
```

Only the staged EXE needs to be kept after verifying the copy. Staging checks the
music and sound effects for all five scenes, links the asset directories and makes
a private `usershader` copy. Use `tools detach $stage` before removing a stage.
For a timed offline startup check use
`uv run --locked unpack-pc tools run $exe --windowed --seconds 60 --elevate`.
It restores the benchmark's own `config.ini` after closing the process.
Add `--crash-dumps "$work\crashes"` with a fresh directory to collect minidumps.

The capture reached VA `0x15b9bd6`. The original and secondary import arrays
have 329 and 327 slots respectively. The initial rebuild faulted writing to
`0x1b26d16`. The runnable splits the final three `.rdata` pages at RVA
`0x1726000` into writable `.rdtail`. The analysis PE reverses that split and
verifies the resulting SHA-256. It uses standard IDA analysis. The game-specific
Season 2 function recovery does not apply. Use `tools export` with `--build Benchmark`
to create the [standalone benchmark dump](https://github.com/ddon-research/ddon-data-s1/blob/main/binaries/README.md) in `PC_Benchmark`.

## Season 1.1 on Windows 11

Build `01010004` has one launcher, one boot helper and the game. The existing
recovery folder (`D:/research/DDON-binaries/IDA9.5/PC_DDON_01010004_2015_10_15`)
has the verified working set. Run `playtest\DDO.exe` directly for offline startup.
The original `DDO_v1.1.0_unpacked.exe` beside the IDA database is the analysis input.
Keep it unchanged. To reproduce the working set, choose a fresh directory.

```powershell
Set-Location D:\ddon-data-s2\tools\unpack-pc
$game = 'D:\DDON_01010004'
$work = 'D:\DDON-work\01010004'
$stage = "$work\playtest"
New-Item -ItemType Directory -Path $work -ErrorAction Stop | Out-Null
uv run --locked unpack-pc dump "$game\DDO.exe" --out "$work\DDO.exe" --elevate
if ($LASTEXITCODE) { throw 'Game capture failed' }
uv run --locked unpack-pc tools stage $game $stage --exe "$work\DDO.exe"
if ($LASTEXITCODE) { throw 'Game staging failed' }
uv run --locked unpack-pc dump "$game\ddo_launcher.exe" --out "$stage\ddo_launcher.exe" --elevate
if ($LASTEXITCODE) { throw 'Launcher capture failed' }
Copy-Item -LiteralPath "$game\ddo_boot.exe" -Destination $stage
uv run --locked unpack-pc dump "$game\ddo_boot.exe" --out "$work\ddo_boot.pe" --elevate
if ($LASTEXITCODE) { throw 'Boot capture failed' }
uv run --locked unpack-pc tools run "$stage\DDO.exe" --windowed --seconds 100 --elevate
```

`tools run` stops the process at the time limit and `--windowed` restores the
shared `config.ini` afterwards. Add `--crash-dumps "$work\crashes"` with a new
directory to collect Windows minidumps for `DDO.exe` or `ddo_launcher.exe`.
For keyboard input choose **マウス・キーボード** on the first screen.

Two independent startup faults were reproduced on Windows 11 build 26300.

* **Page permissions.** The client wrote to `0x1b8c328` and `0x1b8beb1`.
  The rebuild splits the final three pages of `.rdata` at RVA `0x178b000`.
  The launcher wrote to `0x109f447` and needs two pages from RVA `0xc9f000`.
  Both keep the CRT tables read-only.
* **Shared save.** The signed and rebuilt clients both faulted writing to
  address zero at `0xfabbcd` while reading the existing profile. Changing the
  filename to `savedata.s01` let the same rebuilt game initialize a private save
  and reach the title screen. Both files live under
  `%LOCALAPPDATA%\CAPCOM\Dragon's Dogma Online`. The exact incompatible field
  remains unknown. Configuration and character edit files still use the shared folder.

`analyze` reverses the save-name and section changes in a new game PE and verifies
it byte for byte against the historical analysis hash. Use `ida` on that PE or
the boot PE for standard IDA analysis. The launcher supports `analyze`, `ida` and
`tools review`. The 2.3 game projection and `tools play` remain Season 2 workflows.
The unmodified launcher origin produces `H-12029` offline.
Season 1 server login and gameplay are unverified.

## Launchers and boot

Both Season 2 installs contain the same 2.3 active and 2.2 backup launchers. Process each
launcher once. Reuse `$game` and `$work` from the example above.

```powershell
$name = 'ddo_launcher'  # or __ddo_launcher
uv run --locked unpack-pc dump "$game\$name.exe" --out "$work\$name.exe" --elevate
if ($LASTEXITCODE) { throw 'Dump failed' }
uv run --locked unpack-pc analyze "$work\$name.exe" --out "$work\$name.pe"
if ($LASTEXITCODE) { throw 'Analysis failed' }
uv run --locked unpack-pc ida "$work\$name.pe"
```

The two boot helpers differ. Run this once per installation with its own `$work`
folder. Boot capture produces the analysis PE directly. Skip `analyze` and keep
the signed original in the playtest folder.

```powershell
New-Item -ItemType Directory -Force "$work\boot" | Out-Null
$boot = "$work\boot\ddo_boot.pe"
uv run --locked unpack-pc dump "$game\ddo_boot.exe" --out $boot --elevate
if ($LASTEXITCODE) { throw 'Boot capture failed' }
uv run --locked unpack-pc ida $boot
```

| Input | What changes for execution | What changes for IDA |
| --- | --- | --- |
| `DDO.exe` March / May | Restore both import tables. Give May's last two writable pages their own section. | Project discontinuous code and rebuild function ranges in three passes. |
| `ddo_launcher.exe` 2.3 / `__ddo_launcher.exe` 2.2 | Split the last two / one pages of `.rdata` at RVA `0xCA1000`. Keep the original URL. | Restore the measured analysis header and original URL, verify the round trip, keep both code sections and screen the results. |
| `ddo_boot.exe` | Use the installed helper unchanged. | Capture the restored application entry and both import arrays. Verify the PE against the matching build profile. |

A launcher `.unpacked.pe` also works as input to `dump`. This regenerates
the original-URL runnable offline. For actual local play, [stage the launcher](#run-a-launcher-locally)
with the game and matching boot helper. A URL change alone cannot supply the assets or server.

## What dump keeps

The tool selects a supported profile by SHA-256. Close the game first. Live `dump`
runs a temporary staged copy with inbound and outbound traffic blocked for that
executable. It compares three original entry point captures, restores the imports,
checks the final hash and removes temporary files, junctions and firewall rules.
Administrator rights are needed for live capture. Use `--elevate` or an elevated
console. Linked asset directories point at the installation. Writes through links affect the originals.

If a profile or hash fails, run `uv run --locked unpack-pc tools inspect` on the original EXE.
For a recognized launcher, a set of three samples can miss bytes that vary between runs.
If the tool reports `launcher capture differs from the verified view`, repeat the live
dump with fresh samples. Replaying the same BIN and JSON gives the same result.
For byte comparisons, use the saved `.unpacked.pe` for `analyze` and apply the
[local URL](#change-only-the-launcher-startup-url) before comparing with a playtest EXE.

Unknown builds have no verified runnable workflow.
By default the raw image stays in memory. Use `--keep-image` only to repeat the
rebuild without running the client again. Keep the BIN and its JSON private.

```powershell
uv run --locked unpack-pc dump "$game\DDO.exe" --out "$work\first.exe" --keep-image "$work\oep.bin" --elevate
uv run --locked unpack-pc dump "$work\oep.bin" --from-capture --out "$work\repeat.exe"
```

## Recover missing functions in the IDA database

For Season 2 games `analyze` verifies the projected PE hash and records the source path and hash in
the game index. Keep the matching executable for the range comparisons. If it moved,
use `ida $view --exe $client`. With an `expanded` directory the tool can also
locate `..\playtest\DDO.exe`. Supply `--out DIR` to keep the new results in a
separate existing directory. IDA records the path of the original analysis PE.

The tool seeds known entries and runs auto-analysis. Each of three passes
reads the current function chunks, plans repairs in memory and verifies the
resulting boundaries. New calls found in one pass inform the next. All three
passes run in one temporary database. The tool reopens a private copy to
check the input hash, source path, function count, projected functions and
`WinMain`. It publishes the results only after verification and review succeed.

Run one IDA job at a time. If IDA reports a hash mismatch, compare the input
with the index and check that another analysis job is not using the same files.
The following counts are reference results for IDA 9.5.

| Input | Saved functions | Projected game functions checked in addition to WinMain | Targeted review entries |
| --- | ---: | ---: | ---: |
| March | 127,870 | 144 | 3,623 |
| May | 128,058 | 143 | 3,638 |
| Launcher 2.2 | 41,482 | n/a | 813 |
| Launcher 2.3 | 41,546 | n/a | 859 |

The [range planner](src/unpack_pc/ranges.py) reads sorted pairs of RVA and byte count from
the playable image at preferred base `0x400000`. The March table starts at
`0x24B02F1` with 108,371 records. May starts at `0x26CD6CD` with 108,668.
The first IDA snapshots matched 70,567 and 70,864 records exactly. A record can
include unused bytes or describe part of a routine, so its end is an upper bound.

* Require an aligned, unowned start with a direct call, a branch or a HIGHLOW
  reference. Without a table record, a pointer must be the immediate operand of
  a decoded `push` or `mov` in an existing function. This excludes jump-table loads.
* Walk both paths of conditional branches. Reject overlapping instructions, interior
  gaps, unknown direct callees and exits that cannot be resolved. Stop at a return
  or a tail jump to an established entry. Require identical reachable bytes in both
  images. IDA must decode the same instruction lengths.
* For a jump to an existing tail, share the exact chunk with its additional caller
  if the entire tail decodes. Keep the old owner. The tool rejects other changes to existing function boundaries. Automatic discoveries are counted separately.

### Read the results

- In `.pe.json`, compare each span's `original`, `analysis`, `sources` and `fixups`.
  May's `.overlap` section uses synthetic addresses. Translate them with the PE section table.
- In `.pe.report.json`, check `winmain` and `function_checks` for `contiguous: true` and
  `jumpouts: 0`. A null count means decompilation failed or was unavailable.
  Check `WinMain` at `0x8D9B20` in March or `0x8D9EC0` in May.
- In the review CSV, start with `jumpout`, `outside-transfer` and `masked-target`.
  Match each site to its target in column order. For `outside-call` through an overlap,
  the target is the fragment's continuation. Inspect `nonreturn-call` for truncated loops.
  Treat fragment owners, interior tails, missing entries and unowned chains as leads.

### Check every saved function

Add `--all` to `ida` for an additional `.pe.audit.csv`. This can take much longer.
To check an existing closed database beside its PE, run just the review. All reviews
open a private copy and close without saving.

```powershell
uv run --locked unpack-pc tools review $view --out "$work	argeted.csv"
uv run --locked unpack-pc tools review $view --all --out "$workall.csv"
```

The exhaustive game review freezes the saved starts and checks the output for
missing, duplicated or reordered entries. Hex-Rays can discover new functions
during a run. `no-jumpout` only describes the pseudocode. A function may still
end too early, and a missing function has no saved entry to screen.

### Check coverage beyond the initial launcher screen

The default screen checks both mapped code ranges and selects the entry point,
short jumps, functions with five or more chunks and transfers or chunks in the
second section. Set `$image` and `$peer` to the two launcher PEs beside their closed databases.

```powershell
uv run --locked unpack-pc tools review $image --all --out "$worklauncher-all.csv"
uv run --locked unpack-pc tools review $image --unowned --out "$workcalls.csv"
uv run --locked unpack-pc tools review $image --compare $peer --out "$workmatches.csv"
```

`--unowned` reports unowned call sites with known targets. `--compare` looks
for missing callees with identical bytes at the same address in the other launcher.
Check both directions. Moved functions and indirect callers require separate evidence.
The tool leaves uncertain launcher boundaries alone.

In the original databases `WinMain` starts at `0x422AA0`. Version 2.3 stops at
`JUMPOUT(0x42BAA1)`. The bytes there decode as two pushes and a return, although IDA
classified the first push as a string. Version 2.2 ends in a call to `0x22A5513` with
no `JUMPOUT`. Both leave the calls at `0x422BAD` (game) and `0x422BBB` (boot) outside
any function. The following cleanup releases `0x2748` bytes and returns with `ret 10h`.
Read this block alongside the entry. The exact path through the intervening code still
needs verification before joining these chunks.

## Optional tools

`uv run --locked unpack-pc tools --help` lists the support commands. None is a
required fourth recovery step.

| Command under `tools` | When to use it |
| --- | --- |
| `inspect` | Read file identity, entry point and version information without executing code. |
| `export` / `verify` | Pass the binaries directory as `--out`. Each `--build` creates one `PC_<build>/pe-dumps` with its own manifest. See [01010004 and Benchmark](https://github.com/ddon-research/ddon-data-s1/blob/main/binaries/README.md) or [02030004, 02030010 and Launchers](../../binaries/README.md). |
| `review` | Check an existing closed IDA database without rebuilding it. |
| `stage` / `detach` | Make a game test directory or remove only its recorded junctions. |
| `run` | Observe a staged EXE offline for a fixed time. |
| `play` | Validate a game folder or monitor a direct local playtest. |
| `launcher` | Assemble a launcher folder, including boot and game for local play. |
| `patch-url` | Change only the startup origin of a runnable launcher copy. |

## Direct game playtest

```powershell
$stage = "$work\playtest"
uv run --locked unpack-pc tools stage $game $stage --exe $client
uv run --locked unpack-pc tools play "$stage\DDO.exe" --check
uv run --locked unpack-pc tools run "$stage\DDO.exe" --seconds 60 --elevate
```

`play --check` does not launch anything. `run` blocks the program's traffic,
monitors windows and dialogs and terminates its test at the time limit.
`--windowed` temporarily changes the game configuration and restores it on exit.
Run an interactive `play` session in an administrator console with a local server.

The resource version, window title and game version in `exe_version` are different identifiers.
Use the game column for the second row of `exe_version` when diagnosing an update prompt.

| Client | Resource version | Window title | Launcher in `exe_version` | Game in `exe_version` | `RVer` |
| --- | --- | --- | --- | --- | --- |
| March | `02030004` | `02.03.002` | `02030001` | `02030003` | `2030004` |
| May | `02030010` | `02.03.007` | `02030001` | `02030008` | `2030010` |

Both installations ship the same launcher. It supplies `LVer=02.03.000.20170216.0` and formats `RVer`
as the resource version in hexadecimal without leading zeroes. The [playtest helper](src/unpack_pc/session.py) sets both arguments.

```powershell
uv run --locked unpack-pc tools play "$stage\DDO.exe" --session "$work\session-01"
```

The helper checks for an existing client and listeners on loopback ports 52099 and 52100
before prompting for a token.
Use the token from your previous test to resume the same character. A new server-generated token
selects a different account. The helper accepts 1–20 ASCII letters or digits.
The token is visible in the running game's command line. Keep tokens, logs and dumps private.

Leave the console open and exit the game normally. The helper restricts the client to local traffic,
records window responsiveness and the exit code in `monitor.log`, and requests minidumps from Windows
Error Reporting in `dumps`. Existing per-game dump settings stop the test so they remain intact.
A handled error or hang can leave no dump. Record the last action, local time and any dialog text.
Stop the server with Ctrl+C in its own console after the test.

When retiring a stage, run `uv run --locked unpack-pc tools detach $stage` first.
Verify the junctions are gone before deleting the private files. A direct game
stage omits boot and launcher. Use the complete local setup for return to launcher.

## How boot, launcher and game fit together

**Use the signed boot helper for play and the unpacked PE for IDA.** The installed
helper restores 91 bytes over its entry point. The restored code takes an indirect
route to the C runtime, so the game and launcher entry check missed the handoff.
Boot capture runs in isolation without a launcher. See the [static dump guide](../../binaries/README.md#boot-coverage)
for the measured entry addresses and coverage. The file operations below were
observed separately in playtests with staged launchers.

`ddo_boot.exe` starts the active launcher and applies pending launcher replacements.
Both installed copies are signed by CAPCOM and report `1.0.0.1`, but their SHA-256
prefixes differ (March `982d5142339b158f`, May `1404b852fb17b26e`).

| File in the installation | Role |
| --- | --- |
| `_ddo_launcher.exe` | Staged launcher update. Absent in both installations at inspection. |
| `ddo_launcher.exe` | Active launcher, currently 2.3. Checks versions, handles updates and starts the game. |
| `__ddo_launcher.exe` | Previous active launcher, currently 2.2. |
| `DDO.exe` | Game client. Start this directly for the local playtest. |

In isolated tests on both builds, boot moved the active launcher over the backup,
promoted the staged file to active and started it. With no staged file it started the
active launcher and left the backup alone. With only a backup or only a staged file,
startup failed with Windows error 2 (file missing). A test launcher received zero
arguments both with and without a quoted `addr`, `port`, `token`, `DL` string passed to boot.

In both launcher databases, `0x415680` references the staged filename. The launcher
can restart through boot (`0x4220C0`) or start the game directly (`0x4224A0`, including
`LVer` and `RVer`). After the game loop, a flag in `WinMain` can send the player back
through boot (March call at `0x8D9F7A`, May at `0x8DA31A`). Use a complete launcher stage for this return path.

## Run a launcher offline

```powershell
$image = "$work\ddo_launcher.pe"
$target = "$work\offline"
uv run --locked unpack-pc tools launcher $image $game $target
uv run --locked unpack-pc tools run "$target\ddo_launcher.exe" --seconds 60 --elevate
```

Both original and rebuilt launchers require `nativePC/system/texture/sysfont_AM_NOMIP.tex`.
With the assets available, the generic rebuilds crashed during startup. The originals
wrote into the final two `.rdata` pages for 2.3 and the final page for 2.2. The runnable
copies split just those pages into a writable section at RVA `0xCA1000`. Everything
after the first 1,024 bytes stays identical to the retained image.

Both versions reached the same offline communication error (`H-12029`) as the signed
launchers and stayed alive for 60 seconds. A garbled dialog can result from decoding
the Japanese text with the Windows ANSI code page. The connection error was expected
with traffic blocked. The separate local stages below were used for game handoff.

IDA shows the startup request builder at `0x432AE0` in 2.3 and `0x432AF0` in 2.2.
Both use `https://startup-server.dd-on.jp/startup/entry/ddo/opening_address` with
a version query. The test did not contact that host or substitute another endpoint.
Rumi's 03040008 captures in `ddon-data/packets/http/03040008` describe Season 3.

## Run a launcher locally

The recovery folder's `launchers` directory is the server's `launcher_root`. Its
`2.3/playtest` and `2.2/playtest` directories contain the complete March setups.
The server embeds the launcher page, styling, scripts and images. Each playtest
directory supplies the local game and launcher files for its download catalogue.

The May test uses `02030010/launchers/2.3/playtest` under the recovery folder and
`server-may-playtest.toml` in the server release directory. It completed character
creation, gameplay, save, logout and return through boot. It uses May client files
and March server gameplay data. Run only one server configuration at a time.

1. In `D:\ddon-s2-server\target\release` start `.\ddon-s2-server.exe serve --config server.toml`.
   Keep the server open. The local configuration points `[download] launcher_root` at
   the recovery folder's `launchers`. Login and download bind to IPv4 loopback.
2. Start `ddo_boot.exe` in the chosen `playtest` folder. Use a local test token
   of 1–20 ASCII letters or digits. Never supply an actual account password.
3. Select **Local login**, wait for the version check, then select the green
   **ゲームスタート** button. Keep the same token to continue a character.
   The game may start boot again when leaving the title screen.

To reproduce either local directory from this repository, set `$root` to a new
launcher root and `$recovery` to the existing recovery directory. Use a fresh destination.

```powershell
$recovery = 'D:\research\DDON-binaries\IDA9.5\PC_DDON_2.3_recovery_2026-12-15'
$root = "$work\launchers"
foreach ($v in '2.3','2.2') {
    $image = (Get-ChildItem "$recovery\launchers\$v\*.pe").FullName
    uv run --locked unpack-pc tools launcher $image D:\DDON_02030004 "$root\$v\playtest" --local "$recovery\02030004\playtest\DDO.exe"
    if ($LASTEXITCODE) { throw 'Launcher staging failed' }
}
```

The tool validates the rebuilt launcher and the matching game, boot and resources.
It replaces the single startup origin in a new copy. No DNS, hosts, certificates or
system proxy changes are needed. Other URLs remain in the programs. Use local-only
network isolation for experiments. Only test with the local catalogue. The system
and shader folders are private, but movie, rom, sa and sound are junctions. Writes
through them affect the installation. Before removing a local copy, use
`uv run --locked unpack-pc tools detach <playtest-folder>` and verify the junctions are gone.

See the [server reference](../../../ddon-s2-server/docs/developers/reference/launcher.md)
for the two native versions, observed requests, artwork sources and test limitations.

## Change only the launcher startup URL

Use a runnable `playtest` launcher and choose a new output file.

```powershell
$source = "$recovery\launchers\2.3\playtest\ddo_launcher.exe"
$output = Join-Path $env:TEMP 'ddo_launcher-local.exe'
uv run --locked unpack-pc tools patch-url $source --out $output --url http://127.0.0.1:52099
```

The output must be a new `.exe`. Omitting `--url` uses the same loopback address.
The tool accepts an HTTP or HTTPS origin with an ASCII hostname or IPv4 address
and optional port. It strips one trailing slash. The origin fits in 31 bytes. The
launcher appends the path and query itself. Use a server you control.

The tool checks the runnable SHA-256 after substituting the original origin in
the hash input. This permits retargeting a previous output and rejects changes
elsewhere. It zero-pads the slot at file offset `0x9437B8` (2.3) or `0x9427B8` (2.2).
To restore the original in another copy, pass `--url https://startup-server.dd-on.jp`.
No executable is launched. The original signed EXEs and IDA `.pe` files are unsupported.

The standalone output needs the normal staged files to run. Boot expects the active
name `ddo_launcher.exe`. A changed launcher also needs a matching catalogue digest.
Restart the server after staging. The current local server requires its configured
loopback address and Host header. Patching an origin alone does not enable remote hosting.

## Development

[pyproject.toml](pyproject.toml) registers the command and [cli.py](src/unpack_pc/cli.py)
defines its arguments. [Build profiles](src/unpack_pc/profiles.py) contain the verified
identities of the supported executables.

Run `uv run --locked pytest -q` for the offline tests, `uv run --locked ruff check`
for lint and `uv run --locked ruff format --check` for formatting. These need no game files,
administrator rights, server or IDA installation. Keep private captures, databases,
game assets and playtest results outside Git.
