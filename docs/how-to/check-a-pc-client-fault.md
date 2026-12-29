# Check a suspected PC client fault

Find out whether something that looks wrong in the PC client is a fault of the game's code,
of the playable rebuild or only of IDA's decompilation.
[Why PC functions can look broken in IDA](../explanation/pc-client-analysis.md) explains the files and the reasons.

You need three files of one build: the playable executable, the analysis image and the IDA database.
March uses resource version `02030004` and May uses `02030010`.
The files named here are not in the repository. [`tools/unpack-pc`](https://github.com/ddon-research/ddon-data-s2/tree/main/tools/unpack-pc)
makes them from your own copy of the client.

1. **Check the inputs.** Compare the SHA-256 of `playtest/DDO.exe` with `source_sha256` in
   `.expanded.pe.json`. The analysis image's SHA-256 must match `sha256` in both the index
   and `.expanded.pe.report.json`. If they disagree, locate the matching files first.
2. **Follow the transfer.** Record the instruction and target addresses. Compare the same
   addresses in the playable file and the analysis image. Check the index's `masked_gaps`
   and the function's `spans`. May's `overlaps` also maps four displaced entries.
3. **Check the decompilation.** Compare the disassembly with the last lines of pseudocode.
   Look for a missing loop, a split function or a call marked as never returning.
   A blank decompilation result means the check was unavailable.
4. **For a crash, record the build, last action, exception code and module offset.**
   Compare the same action with the original client under matching conditions where possible.
   Keep dumps and account tokens private.

| Finding | Where to investigate |
| --- | --- |
| The target exists only in the playable file | The analysis image and its reconstruction records |
| Both files contain the continuation, but pseudocode ends early | IDA's function boundaries and call analysis |
| Only the playable rebuild fails reproducibly | The rebuild, its startup state and the crash trace |
| Both clients fail at the same step | Shared assets, server settings and the failing game path |

Keep the working executable unchanged while investigating a decompiler warning.
