# Why PC functions can look broken in IDA

See [why we keep the PC binaries](pc-binaries.md) for what the Windows clients
can establish alongside the PS4 executable and reconstructed C++.

A `JUMPOUT` means Hex-Rays found a transfer it could not express within the function it recovered.
The processor follows the instructions at the destination. It never uses IDA's function boundaries.
A warning alone tells you little about whether the game will crash.

## Which file changed?

| File | What it contains | What to use it for |
| --- | --- | --- |
| Original `DDO.exe` | The distributed client and its loader | Keep as the reference for that build. |
| `playtest/DDO.exe` | A runnable rebuild that retains startup logic and scattered code | Play and investigate runtime faults. |
| `expanded/*.expanded.pe` | A separate image with rewritten instructions and some code omitted | Inspect reconstructed game logic. Never launch it. |
| `expanded/*.expanded.pe.i64` | IDA's database for that image | Inspect function boundaries, references and pseudocode. |

## Three reasons a routine can look incomplete

1. **The original code is fragmented.** The protection can scatter one routine across several
   locations. Capturing the loaded client preserves those jumps.
2. **The analysis image leaves something out.** In May, the playable client jumps from
   `0x8D9F01` to `0x21D6F09` in `WinMain`. The earlier analysis image omitted the destination.
   Restoring the missing instructions required changing bytes in the analysis image.
3. **IDA inferred the wrong control flow.** If IDA decides that a call never returns, pseudocode
   can lose the rest of a loop without showing a warning. Check the instructions after the call
   and the callee's return paths.

A runtime fault needs separate evidence. An early May rebuild crashed during startup because
the game wrote to two pages the rebuild made read-only. Correcting their permissions in the
playable rebuild resolved that startup failure. Successful playtests cover only the paths exercised.

[Check a suspected PC client fault](../how-to/check-a-pc-client-fault.md) before deciding which file to change.
