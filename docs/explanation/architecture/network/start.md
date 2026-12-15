# Starting the game

What the client does between its start and its first login packet: how it reads its command line, how it checks its own version against a download server before it connects, which error code each failed check shows, and how the login connection's challenge is checked. It belongs to the [Network](index.md) section; [The connection](connection.md) explains the transport underneath.

!!! warning "Partial"
    This page describes the [PC client](../../../reference/glossary.md#pc-client), build 02030004, whose start differs from the PS4 build's in a few checks. Its addresses are those of the unpacked `DDO.exe` (image base 0x400000), read in IDA's disassembly, which only corroborates; the names come from the [PS4 client](../../../reference/glossary.md#ps4-client)'s [DWARF](../../../reference/glossary.md#dwarf) wherever the PS4 code is the same function. A real 2.3 client has been run against a server through the download check, the certificate notice and the challenge, up to its character list, as the sections below say.

## The overview

The picture follows one start from the command line to the login request. An arrow is a message on the network, solid for a request and dashed for an answer; a note is a check the client makes, with the function that makes it and the error code a failure shows.

```mermaid
--8<-- "diagrams/architecture-start-sequence.mmd"
```

Legend: the client's lifeline is on the left; the download server and the login server are outside the client, and may be one machine.

The client's checks form a chain: each one must pass before the next runs, and each failure ends the start with its own message. The diagram shows that chain; a state is a step of the client, an arrow the outcome that leads to the next.

```mermaid
--8<-- "diagrams/architecture-start-checks.mmd"
```

Legend: red, an end with an error code or the update message; the others are the normal path.

## The command line

The client is started with one argument that holds its settings, for example `"addr=127.0.0.1 port=52100 token=… DL=http://127.0.0.1:52099/win/ LVer=02.03.000.20170216.0 RVer=2030004"`. WinMain (0x8D9B20) finds each setting with `strstr` on `GetCommandLineA()` and copies its value up to the first space, so the settings may stand in any order, inside one argument or several. Each has a length limit and a reader:

| Setting | Limit | Read by |
| --- | --- | --- |
| `addr=` | 127 characters | the login connection (0xA9A7C0, from 0x7412B0) |
| `port=` | 5 characters, parsed as a decimal number | the title (0x742B30) |
| `token=` | 20 characters | the login connection, which sends it after the challenge (0xA9A7F0, in 0x7412B0) |
| `DL=` | 255 characters | the patcher, which takes it as the download server's address (0xA25600, as the PS4's `sHttpPatch::registDLServer` does) |
| `LVer=` | 63 characters | no direct reader found after WinMain |
| `RVer=` | 63 characters, also stopping at `"` | the title screen only, which prints it beside the version (0xDB3A6F, `"%s%02x.%02x.%03x : %s"`) |

The active PC launcher supplies `LVer=02.03.000.20170216.0` and formats `RVer` as the resource number in hexadecimal without leading zeroes. The only direct reference found for `LVer` was in WinMain. The title displays `RVer`. Neither field supplies the game version compared in the download check. Protected code could contain additional readers.

Two details of the copy matter to whoever writes the line. The copy of `DL` stops only at a space, not at a closing quote, so `DL` must not be the last setting inside the quotes: its value would take the quote with it. And `addr` is first tried as a numeric address with `inet_addr`, then resolved with `gethostbyname`, which answers IPv4 only *(inferred: 0x11BBAF0 is taken to be the login socket's resolver)*.

WinMain also reads two switches of its own, `--makeNative` and `--makeAddNative`.

## Choosing Game Start

The title menu's keys are not built into the code: they come from the key settings file `keycustom/key_custom_preset00.kcp` (an `rKeyCustomParam`, in the archive `rom/keycustom/key_custom.arc`), and the executable's table at 0x1A8C290 names each action. In the default preset `UI_DECIDE` is <kbd>E</kbd>, `UI_CANCEL` is <kbd>Esc</kbd> and the arrows move the cursor; <kbd>Enter</kbd> is `UI_DIRECT_CHAT`, so it does not choose **Game Start** *(read from the files; not yet seen in a run)*.

## The download check

When the player chooses **Game Start**, the client first asks a download server whether it is up to date, and connects to the login server only if it is. The title's state machine (0x417030) runs this check only when `port` is not 0: a port of 0 skips the check (0xA9A8D0), but also breaks the login. The patcher (`sHttpPatch`, [`HttpPatchDL/`](/recompilation/src/DD_ONLINE/prog/HttpPatchDL/)) fetches two files from the `DL` address over WinHTTP (`WinHttpOpenRequest` and `WinHttpSendRequest`, 0x8D77F0), each saved to `temp/dl_file.tmp` before it is parsed. The request set-up (0x8C9C80) also names `dlinfo` and `filelist`, which a start was not seen to fetch.

### `exe_version`: the executables

The first file, `<DL>exe_version` (requested in 0xA256C0), lists the launcher and the game. Its parser (0x8CED70; the PS4's `ExeVersionListener::secceedAfter`, 0x59FB40) drops the carriage returns, splits on line feeds and skips empty lines. Each other line must have exactly five non-empty fields separated by commas:

1. the version, hexadecimal (0x8D6700: up to 8 digits, an optional `0x`, and 0 on any other character);
2. the file's name;
3. its size, decimal (0x8D6620: up to 10 digits);
4. its SHA-256, 64 hexadecimal digits read as 32 bytes (0x8D6670);
5. its kind, hexadecimal, stored only.

For example:

```text
02030001,ddo_launcher.exe,32804824,9018063F9F0B2546847F9199B904A475EB14E68772F5A3437E8D8618D63F4644,1
02030003,DDO.exe,64515032,B36A542D314E8B65B145BA4FB6F5C685BFC37FDB4895F4E414315F6BD4FF8A05,2
```

The file must have exactly two such lines (0x8CF1E8). Any other count makes the parser record `HPDE_FContent` (`setResultDetail(16, 0)`, 0x8D19A0), which the player sees as H-16; a real client run that was served a one-line file stopped there. The order of the lines decides their meaning, not the kind digit: the first is the launcher, the second the game. Both versions must be non-zero (0x8D09E0, the PS4's `exeVersionCheck` at 0x5A2B60). The name, size, hash and kind are compared with nothing on this path.

The versions are then compared with the ones built into the executable. When the patcher requests the file (`sHttpPatch` state 1, 0xA2543B), it creates the result object with two constants pushed at 0xA2543E, the launcher's `0x02030001` and the game's `0x02030003`; the object (0x8D0CA0, the PS4's `HttpPatchManager::exeVersionCheck`) keeps them beside the two versions read from the file. The fields are the PS4's [`ExeVersionResult`](/recompilation/src/DD_ONLINE/prog/HttpPatchDL/modules/httpPatch/httpPatchResultCtrl.h#L193-L221): `mServerVersionLauncher` and `mServerVersionGameApp` from the file, `mDefineVersionLauncher` and `mDefineVersionGameApp` built in (on PC at +0x2F0 to +0x2FC). The live client holds the same bytes at 0xA2543E.

Only the game is compared on PC. `isMatchGameApp` (0x8D2180, the PS4's [`isMatchGameApp`](/recompilation/src/DD_ONLINE/prog/HttpPatchDL/modules/httpPatch/httpPatchResultCtrl.cpp#L26-L28)) tests the second line's version against `0x02030003`; when they differ the client skips `versionlist`, shows message 15 and quits to update itself (state 19; WinMain then calls 0x8D98E0 with the flag at 0x1F42AE8 set). Real client runs served `02030004` and `02030002` as the game's version, and none passed. The PS4 title (`aTitle::move`, 0x15FA0) also checks the launcher with `isUpdateExeLauncher`; the PC title (0x41749E–0x4174BA) calls only `isUpdate` and `isUpdateExeGameApp`, so the launcher's version only has to be non-zero *(inferred: a scan of every comparison on the launcher's fields found none on this object, but the protected code was not read)*.

The built-in game version is its own constant. It is not the build number, 02030004, nor the title screen's `02.03.002`, which is three separate pushes at 0xDB3A74–0xDB3A78, nor the version resource's 2.3.0.0. The shipped `DDO.exe` is packed, so the two pushes are not readable in the file on disk; only an unpacked dump shows them. The season 3 client has the same code in the clear: at 0xB8BC5E it pushes `0x03040008` and `0x03040002`, and its `isMatchGameApp` (0xA0F090) has the same bytes and no launcher comparison either.

### `versionlist`: the data

The second file, `<DL>versionlist` (requested in 0xA25720), says whether the game's data needs patches. Its parser (0x8CF290) drops the carriage returns and splits on line feeds. The first line must be `version:2`: the text after the colon, read as a decimal number, must be 2, or the parser records `HPDE_FVersion`, shown as H-15. Every line without a comma is read as a hexadecimal version into a list, the header as 0. For example:

```text
version:2
02030004
```

`isUpdate` (0x8D21A0) then compares the list's last version with the client's own: the file `dlinfo/versionlist` in the game's folder, read as hexadecimal (0x8D0FB0), 0x10000 when it is missing. A local version below the last one, in a signed comparison, means the data is out of date, and the client shows message 15 and quits as above. Otherwise the title moves to the login (state 13).

## Error codes

The start's failures reach the player as a dialog with a code. The dialog's formatter (0x9E4A30) picks the code's prefix from its high bits:

| Bit set in the code | Shown as | Example |
| --- | --- | --- |
| bit 31 | `M-%08X` | M-10072EFD |
| 0x40000000 | `A-%d` | A-5, an aborted download (0x40000005) |
| 0x20000000 | `N-%d` | |
| 0x10000000 | `H-%d` | H-16 |
| none | `S-%d` | S-3001 |

*(The letters are inferred from the character switch in 0x59F3F0, whose cases are M, A, N, H and S.)*

An **H** code is the patcher's: 0x4179C0 builds it in its error state as the error code with 0x10000000 set. The error code is the patcher's error category, `HPDErrCategory` ([`httpPatch.h`](/recompilation/src/DD_ONLINE/prog/HttpPatchDL/modules/httpPatch/httpPatch.h#L9-L31)), or the HTTP status when the category is `HPDE_Http` (1) (the PS4's `sHttpPatch::moveExeVerCheck`, 0x7C1440). So a code below 400 is a category, such as H-9 (`HPDE_FOpen`, the downloaded file did not open), H-10 (`HPDE_FRead`), H-15 (`HPDE_FVersion`), H-16 (`HPDE_FContent`) or H-17 (`HPDE_NoMem`), and a code of 400 or more is an HTTP status (0xA2497F), such as H-404. A version of 0 in `exe_version` gives a message with no code.

The codes a start meets, each seen with a real client:

| Code | Meaning |
| --- | --- |
| H-16 | `exe_version` did not hold exactly two valid lines (`HPDE_FContent`). |
| M-10072EFD | The low part, 0x2EFD, is 12029, WinHTTP's `ERROR_WINHTTP_CANNOT_CONNECT`: the download server did not answer *(where the code is raised, and what 0x1007 means, is not traced)*. |
| S-3001 | The login connection's receive loop rejected a packet: a handler returned 0 ([below](#what-3001-means)). |

## The login connection up to the challenge

Once the download check has passed, the title (0x417660) opens the login connection (0x7412B0): it reads `addr` and `port` and connects with a 55-second timeout. The login server opens with its certificate notice, `L2C_LOGIN_SERVER_CERT_NOTICE`, the handshake that [The connection](connection.md#the-handshake) describes; a real client run answered it, so the client accepted the certificate.

### The challenge request

The client's answer is the challenge request, [`C2L_CLIENT_CHALLENGE_REQ`](/recompilation/src/DD_ONLINE/prog/Protocol/LoginSession/C2L.h#L39-L62). Its builder draws 48 random characters (0x7410C0–0x7410DC), the transport key, and stores them on the socket before it sends (the setter 0x736EE0 copies 0x31 bytes, the getter 0x721090 reads them back). It also encrypts a check: the plaintext `0123456789abcdef` with the check cipher at offset 0x188 of the connection (`sub_1158E30`, called at 0x741198), and refuses a ciphertext longer than 16 bytes (0x74119F). The request carries three check fields: `m_ucPasswordSrcSize` (16), `m_ucPasswordEncSize` (the ciphertext's length) and `m_ucPasswordEnc` (a 62-byte field holding the ciphertext).

The check cipher's constructor (0x1157AB0) sets the key string `mofumofu capcom(^-^)`, 20 characters; the season 3 client's constructor (0x13ECE40) is the same. Whether the cipher keeps that key is *inferred*: before encrypting, the builder calls `sub_115A000` (0x741142), protected code that could re-key it.

While building the request, the client also sets the connection's state to 1 (0x741212) and raises network-error dialog 6 with code 0x80E8 (0x741044–0x741051), which it cancels only on success (0x741221).

### The challenge response

From the moment the transport key is stored, the receive loop (0x89E350) decrypts each record with it and reads the packet's 5-byte header, its group, id and sub, from the plaintext (0x89E4AD–0x89E4E9). Before that it uses the fixed key and builds the header itself (0x89E45A–0x89E4A5), which is how the certificate notice is read. So the challenge response, [`L2C_CLIENT_CHALLENGE_RES`](/recompilation/src/DD_ONLINE/prog/Protocol/LoginSession/L2C.h#L69-L113), arrives whole, header and all, under the transport key *(this assumes the cipher flag at +0xF9 stays set after the certificate; no write to it was found)*.

The response's handler, `nLoginSession::CPacket_CERT_CLIENT_CHALLENGE_RES` (registered at 0x183B4C0), reads the packet (0x73D19F) and stores its code at offset 0x64 of the connection, with the state 2 (accepted) or 4 (error) (0x73D1AC–0x73D1D0). When the response's second number is not 0 it stops there and returns 1 (0x73D1D3). Otherwise it checks the password:

1. `m_ucPasswordSrcSize` must be 16 (0x73D1DE), or the handler returns 0;
2. it copies `m_ucPasswordEncSize` bytes of `m_ucPasswordEnc` (0x73D1E9–0x73D21E) and decrypts them with the same check cipher that encrypted the request (`sub_11583F0`, 0x73D242);
3. it compares 16 bytes of the result with `0123456789abcdef` (0x73D247–0x73D2A1): a match returns 1, a mismatch 0.

The server needs no key to pass this: a response that echoes the request's three check fields decrypts, in the client, to the client's own plaintext. The season 3 client's handler (`sub_886970`) makes the same check. A real client run confirmed it: answered with the echo, the client accepted the response and went on to log in.

The game server's connection checks its own challenge response the same way, at 0x68AD0F (size at 0x68ADA1, decryption at 0x68AE05, comparison at 0x68AE15, with its cipher at offset 0x20E8).

### What 3001 means

The receive loop calls each packet's handler through its table (0x89E569). When a handler returns 0 (0x89E57A), the loop returns 0xBB9, 3001 (0x89E64E), and the player sees S-3001. So S-3001 is a rejected packet, not a network failure: a real client run that received a response with all three check fields at 0 closed the connection about 10 ms later. The same 3001 comes from any handler that returns 0, and from a command past the end of the handler table ([Receiving](connection.md#receiving)).

After an accepted response the handler sets the state 2 and the login continues: the client sends its login request with the token (0xA9A7F0 → 0x738660; the step from state 2 to that send was not traced in the code). A real client run shows what follows on the login connection: the login request, then the requests for the login settings, the error message list, the GP course and the character list, with a ping among them, which brought the client to its character selection.

## What is still unknown

- Where the M codes are raised, and what their 0x1007 part means.
- The check cipher's algorithm and key in this build, behind protected code.
- Which of the challenge response's first two numbers is the error and which the result.
- Whether any protected code reads `LVer`, `RVer` or the launcher's version.

The PS4 game ELF contains neither `LVer` nor `RVer` as a string. That finding concerns the game executable alone. The [PS4 and PC startup paths](../../pc-binaries.md#login-crosses-three-boundaries) have separate evidence for the launcher and the game.

A real PC 2.3 client accepted a challenge response with both numbers set to zero. This leaves their individual meanings unresolved. The check cipher's key remains unverified.
