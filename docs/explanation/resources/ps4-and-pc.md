# About the PS4 and PC layouts

Why files from the PC client do not all load in the PS4 code as they are, and why the reconstruction's host translates them instead of leaving the classes out. For readers who know the [wrapper formats](wrappers.md).

!!! warning "Partial"
    The PS4 side is the ELF's DWARF and the reconstructed load code. The PC side is the PC client's data (build 02030004) as the resource census of 2026-11-28 reads it; no PC executable is part of this evidence. The census samples up to 64 files per extension for header fields, and runs every file through the reconstruction's host.

## Two builds, one data set

The reconstruction is built from the PS4 client, build 02020005: its ELF has DWARF, so every class and field is known. The data available on disk is the PC client's, build 02030004. Both are the same game on the same engine, so most files are the same bytes; the differences come from the platforms:

- **Word size.** The PS4 code is 64-bit, the PC client 32-bit. A file that is a memory image of a struct with pointers or `size_t` fields has 4-byte slots on the PC and needs 8-byte slots on the PS4.
- **Record sizes.** An XFS property record is 0x50 bytes on the PS4 (two 16-byte member-function pointers each for getter and setter) and smaller on the PC ([XFS](../../reference/formats/xfs.md#ps4-and-pc)).
- **Platform formats.** Some types exist only on one side: the PC archives hold 90,483 entries of type id 0x724df879, the name hash of `rSoundSourceMSADPCM`, a PC sound format with no class in the PS4 ELF, and 3 entries of 0x53dec7d3 (`rLinkageEnemy`).
- **Versions.** Almost every version matches. The one difference the census finds is `rStageAdjoinList`: its PS4 load accepts version 4, and 8 of its 297 PC files hold 3.

## What the census counts

| | Classes | Files |
| --- | --- | --- |
| Resource classes (roots) | 291 | 245,909 loose files of 290 classes |
| Translated by the host | 51: 22 through `xfs::to_ps4` (32-bit XFS), 29 through `pc32`; for 2 of them (`rGUIMessage`, `rStageAdjoinList`) only some files | |
| Load in the PS4 layout, translated per file at most | 240 | 102,376, of which 102,375 load |
| Translated as a whole class | 49 | 143,533 together with `rPriorityThink`'s file below; 143,129 load |
| Cannot load | `rPriorityThink`: its one PC file names a DTI id the PS4 build lacks | 1 |
| Not a resource class | `rAcquirement`: a namespace in DWARF, with no class or extension | none |

Among the translated classes are the media types (`rTexture`, `rModel`, `rMaterial`, `rMotionList`, `rCollision`, `rRigidBody`), the sound banks and requests, `rGUI`, and tables such as `rQuestList`, `rScenario` and `rZone`. `rTexture` alone has 81,927 files, all of which load after translation.

## Why the host translates

The PS4 code is the evidence: its `load` methods are what the reconstruction reproduces, and they only read PS4 layouts. A class whose PC files differ is still a PS4 class with a PS4 layout known from DWARF. So the host converts each PC file to the PS4 layout when it stages the data, and then runs the unchanged PS4 load over it. A layout difference is therefore never a reason to leave a class out of the reconstruction; only a file the PS4 build itself cannot read is (the census counts 4 `rShlParamList` files that name a class missing from the ELF, refused by the game's own load).

```mermaid
flowchart LR
    pc@{ shape: docs, label: "PC file<br>32-bit layout" }
    stage@{ shape: rect, label: "Host staging<br>xfs::to_ps4 or pc32" }
    ps4@{ shape: docs, label: "PS4 layout" }
    load@{ shape: rect, label: "PS4 load<br>reconstructed" }
    obj@{ shape: stadium, label: "Live resource" }
    same@{ shape: docs, label: "PC file<br>same layout" }
    class pc,same,ps4 res
    class stage host
    class load,obj fw
    classDef res fill:#fef3c7,stroke:#b45309,color:#451a03
    classDef host fill:#fce7f3,stroke:#be185d,color:#500724
    classDef fw fill:#dbeafe,stroke:#1d4ed8,color:#0c1a3d
    pc --> stage --> ps4 --> load --> obj
    same --> load
```

Legend: amber, file bytes; pink, the reconstruction's host, which is not the game's code; blue, the game's code as reconstructed and the object it builds.

The diagram answers: which path does a PC file take before the PS4 code reads it? An arrow is the next step.

## Where this connects

- [Resource lifecycle](lifecycle.md): what the load does once the bytes are in the PS4 layout.
- [Versions and extensions](../../reference/versions-and-extensions.md): the version checks the census compared.
