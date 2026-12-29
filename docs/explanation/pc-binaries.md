# Why keep the PC binaries?

The PS4 executable tells us what the developers called a type and where its fields
sat in build `02020005`. The PC executables let us check what a player running
Season 2.3 actually sent, loaded and saw. We have the Season 2 PS4 game ELF with
DWARF debug information, but no complete, playable Season 2 PS4 installation
to run through login, patching and gameplay. That leaves questions a symbol
table or a successful C++ build cannot settle.

## Choose a build for the question

| Evidence | What it establishes | Where it stops |
| --- | --- | --- |
| PS4 `02020005`, Season 2.2 | DWARF records the declared types, signatures, member offsets and source locations. The ELF contains the compiled implementation for that build. | A PS4 address or member offset needs independent confirmation on Windows. |
| [Reconstructed C++](../index.md) | The recovered resource loaders and packet writers make specific operations readable and testable. Layout checks compare the reconstructed types with PS4 records. | The reconstruction holds nearly every function of the PS4 client, but it cannot run the original launcher, platform services and game loop together. |
| March PC `02030004`, Season 2.3 | The executable, packet list and `nativePC` files provide a common reference for the Windows data set and local server tests. | A finding for March needs a second check before applying it to May. |
| May PC `02030010`, Season 2.3 | The newest Season 2 PC client available here gives us a later game executable and resource set, plus a second runnable client for comparison. | A successful playtest covers the paths exercised with that server configuration. |

A PS4 to PC comparison changes **both platform and revision**. Comparing March
and May holds the platform fixed. For example, both installations contain
byte-identical copies of the active 2.3 launcher and the backup 2.2 launcher.
Their game executables and boot helpers differ. A change in the game's version
check between March and May therefore needs no change in the launcher to explain it.

## Login crosses three boundaries

1. **The player and the account service.** Early PS4 footage shows a Capcom Online
   Games (COG) registration page and a separate confirmation linking a COG ID
   to a Sony Entertainment Network account. This establishes a console user flow
   for that recording. The screens reveal neither the HTTP payloads nor which
   steps a Season 2 PS4 player with a linked account would see.
2. **The launcher and the game.** On Windows, `ddo_boot.exe` starts
   `ddo_launcher.exe`. The launcher obtains the opening address and loads a page
   in its embedded browser. The page can call native functions such as
   `setToVerCheck` and `getNextFlowVerCheck`. These are calls inside the launcher.
   The HTTP requests that follow are a separate part of the exchange. In the
   local test, the page supplied the login host, port and token through this
   interface. The launcher then started `DDO.exe` with those settings, a download
   base and two version labels on its [command line](architecture/network/start.md#the-command-line).
3. **The game and the login server.** The game performs its own download check,
   opens the login connection, processes the certificate notice and challenge,
   then sends its login request. The PS4 [login packet declaration](/recompilation/src/DD_ONLINE/prog/Protocol/LoginSession/C2L.h#L235-L248)
   names the one-time token and platform fields. The [packet writer](/recompilation/src/DD_ONLINE/prog/Protocol/LoginSession/C2L.h#L403-L417)
   writes the token followed by a platform byte. The PC run shows how the game
   receives the token and when the request leaves. The local token selects a test
   account. This test leaves the retired COG authentication exchange unverified.

The [handoff to the game server](features/session.md#two-logins-step-by-step)
adds a separate credential. After character and server selection the client
requests a game session key from the login server and logs in on the game
connection. A trace that reaches the character list proves much less than one
that also reaches the lobby or tutorial.

Starting the game directly exercises the third step. It cannot catch a broken
browser callback, a missing launcher asset or a failure to reopen the launcher
on logout. In a May playtest the client created a character, changed areas, saved,
logged out and returned through boot to the launcher. That run used May client
files and the May download catalogue with March gameplay data on the server.

The [in-game browser](features/in-game-browser.md) has its own callers and page
context. A function exposed to the launcher page needs separate evidence before
assuming that a page opened from the game can call it.

## An update prompt before login

The launcher and game can both request `exe_version` and `versionlist`. In a trace,
identify the requesting process before interpreting a repeated request. The PS4
title code also checks for a launcher update. In the March PC title path, the
game checks its own executable version and the resource version. The launcher
performs its own checks before starting the game.

| PC build | Title screen | Game row in `exe_version` | Resource version | Launcher-supplied `RVer` |
| --- | --- | --- | --- | --- |
| March | `02.03.002` | `02030003` | `02030004` | `2030004` |
| May | `02.03.007` | `02030008` | `02030010` | `2030010` |

Serving the March resource number `02030004` as the game row produced an update
prompt before the client fetched `versionlist`. Using `02030003` let it proceed.
At that point in a trace, changing the account token would address a later step.
The [download check](architecture/network/start.md#the-download-check) explains
which field the client compares. The two PC builds also let us distinguish a
version-specific constant from a shared parser.

## Memory layout, file layout and network bytes

A pointer occupies eight bytes in the PS4 ELF and four in the 32-bit Windows
client, even on a 64-bit Windows host. Replacing an eight-byte pointer with a
four-byte pointer can change the alignment of the next field, the size of the
class and the stride of an array. Halving all the PS4 offsets would also move
fixed-width fields that kept their size. Match fields by their use in the PC
reader or writer before assigning offsets.

The distinction matters in three different places.

- **In memory**, the PS4 login packet holds an `MtString` at offset `0x8` and
  the platform byte at `0x10`. These offsets describe one PS4 object.
- **On the wire**, the writer serializes the string value and then the platform
  value. Copying a block of memory at those offsets would include the wrong
  representation. Check the [packet writers and numbers](architecture/network/packets.md)
  against the target PC build and a trace of that operation.
- **On disk**, some formats encode platform-sized offsets. PC [XFS](../reference/formats/xfs.md#ps4-and-pc)
  uses four-byte offset slots and smaller property records. The load host translates
  those records before calling the reconstructed PS4 loader. Other formats have
  fixed-width fields and need no such widening.

The [March resource census](resources/ps4-and-pc.md) found 51 classes needing
translation for at least some files. It also found eight of 297
[`rStageAdjoinList`](../reference/resource-classes/stage-and-map/rStageAdjoinList.md)
files at version 3 while the PS4 loader accepts version 4. In a `.sal` file,
that version is a four-byte integer immediately after the magic at offset zero.
A pointer-size conversion
cannot resolve a format-version mismatch. The files establish which versions exist.
The corresponding PC loader is where to check which versions it accepts and how
it reads them.

## Which PC file answers a question?

Keep the distributed executable as the identity of the build. Use the verified
runnable for playtests and the separate analysis image for disassembly. IDA's
function boundaries and the projected instructions can differ from what the game
executes. [Why PC functions can look broken in IDA](pc-client-analysis.md) explains
how to tell those differences apart. When reporting a discrepancy, identify the
build, the process, the file and whether the evidence came from debug information,
code, a resource file or an observed run.
