---
status: partial
---

# rLinkageEnemy

An enemy-linkage resource that three enemy archives carry but the [season](../../glossary.md#season) 2 PS4 build does not register: the [ELF](../../glossary.md#elf) has no class, no DTI and no code for it *(the name comes from the archive entries' type id, the CRC of `rLinkageEnemy`; its purpose, enemies linked to one another, is [inferred](../../glossary.md#inferred) from the name alone)*.

## At a glance

| | |
| --- | --- |
| Extension | none in the ELF; the [PC client](../../glossary.md#pc-client) (season 3, 03040008) names `lae` beside the class, a lead only |
| [DTI](../../glossary.md#dti) id | `0x53dec7d3`, the archive entries' type id, which is the JAMCRC of `rLinkageEnemy`; no DTI of it in the ELF |
| [Base chain](../../glossary.md#base-chain) | not in the ELF's [DWARF](../../glossary.md#dwarf) |
| Category | [Game data (other)](index.md) |
| Header | none: the reconstruction has no type for it |

## Status

!!! warning "Partial"
    Not one of the [census](../../glossary.md#census)'s 291 [roots](../../glossary.md#root). The host keeps its bytes (`HostKeptBytes`, one host class for it and [rSoundSourceMSADPCM](../sound/rSoundSourceMSADPCM.md)) and writes them back unchanged, so the archives [round-trip](../../glossary.md#round-trip), but the class itself is not proven by the game's code. The exit is a PS4 build whose ELF has the class; none of the four older PS4 builds or the launchers has the name in its strings.

| | |
| --- | --- |
| In scope | no: not a census root |
| Files | 3 archive entries, in `EM022000.arc`, `EM080400.arc` and `EM080500.arc` |
| [Load and save](../../glossary.md#load-and-save) code | none in the ELF |
| Load | 3 of 3 kept by a host class |
| Status | not a root; kept as bytes |

## Inner workings

The PC client's strings name nested classes `rLinkageEnemy::cEmInfo` and `rLinkageEnemy::cEmParamInfo`, among others; they are leads from another build, not facts of this one, and the page records no members.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rArchive](../archive-and-container/rArchive.md) | inner: 3 archive entries, kept by a host class in the [harness](../../glossary.md#harness) |

## Sample files

| File | Bytes | Folder |
| --- | --- | --- |
| `EM/EM022000.arc:obj\em\em022000\le\em022000` | 72 packed, 154 unpacked | `EM` |

The PC client's archives hold no file of this class, so its text dump has no sample document.
