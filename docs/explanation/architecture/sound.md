# About sound

How the client plays sound: one sound system on the platform's audio library, banks and requests as resources, a chain of effects, and the game's sound units and managers. For readers who know the [resource system](../resources/lifecycle.md).

!!! warning "Partial"
    The classes and members are DWARF declarations. Of the sound code's methods with code in the reconstruction bundle of 2026-11-28 (the `sSound`, `rSound`, `cSound`, `nSound` and `uSound` files), 1,172 of 1,733 have bodies. Playback itself, from a request to a voice, rests on structure.

## The pieces

| Piece | Classes | Where |
| --- | --- | --- |
| The system | `sSound : cSystem` on the platform's NGS2 library (an `SceNgs2Handle` member), `sSoundExt : sSound`, the game's `sSoundManager` | `XFramework/sSound.h`, `DD_ONLINE/prog/` |
| Banks and sources | `rSoundBank`, `rSoundSource`, `rSoundSourceStreamAT9`, `rSoundStreamSourcePackage` | `XFramework/` |
| Requests | `rSoundRequest`, `rSoundStreamRequest`, and the game's `rSoundAttributeSe`, `rSoundMotionSe`, `rSoundSequenceSe`, `rSoundBossBgm` | `XFramework/`, `DD_ONLINE/prog/` |
| Shaping | `rSoundCurveSet`, `rSoundDirectionalSet`, `rSoundDirectionalCurve`, `rSoundEQ`, `rSoundReverb`, `rSoundSpeakerSet`, `rSoundSubMixerSet` | `XFramework/` |
| Effects | `cSoundCompressor`, `cSoundLimitter`, `cSoundMultiBandEQ`, `cSoundPanner`, `cSoundPicolaPitchShift`, `cSoundSilentDetectFilter`, `cSoundMeterRms`, `cSoundEffect` | `XFramework/` |
| Physics sound | `cSoundPhysicsRigidBody`, `cSoundPhysicsSoftBody`, `cSoundPhysicsJoint`, `rSoundPhysicsList` | `XFramework/` |
| In the world | `uSoundGenerator : uSoundZoneBase` and the `nSoundGenerator` contents (`cSeContents`, `cSeqSeContents`, `cStreamContents`) | `DD_ONLINE/prog/` |

28 of XFramework's compile units are sound units.

## From a request to a voice

The question the diagram answers: which resources does a sound pass through before it plays? An arrow points from a resource or object to what it feeds *(inferred from the class names and members; playback's bodies are not examined here)*.

```mermaid
flowchart LR
    req@{ shape: doc, label: "rSoundRequest<br>or a game SE table" }
    bank@{ shape: doc, label: "rSoundBank<br>programs" }
    src@{ shape: doc, label: "rSoundSource<br>or AT9 stream" }
    voice@{ shape: rect, label: "sSound voice<br>volume, pan, 8 channels" }
    fx@{ shape: procs, label: "effects<br>EQ, compressor, reverb" }
    out@{ shape: stadium, label: "NGS2 output" }
    class req,bank,src res
    class voice,fx fw
    class out ext
    classDef res fill:#fef3c7,stroke:#b45309,color:#451a03
    classDef fw fill:#dbeafe,stroke:#1d4ed8,color:#0c1a3d
    classDef ext fill:#f1f5f9,stroke:#64748b,color:#0f172a,stroke-dasharray:5 3
    req --> bank --> src --> voice --> fx --> out
```

Legend: amber, resources loaded from files; blue, the sound system's objects in memory; grey with a dashed border, the platform's audio library.

A voice's state in `sSound` is per channel and per listener: eight effect sends (`mEffectSendLevel[8]`), LFE and centre volumes, surround volumes and panner gains over eight channels, distances and speaker positions for four listeners, a Doppler scaler, filter frequency, gain and Q, and extra volume, pitch and pan. The frame steps sound at `MOVE_PROFILE_420_MOVE_SOUND`, after the camera and physics ([Main loop and threads](main-loop.md#the-order-of-a-frame)).

## Files

The PC client's sound banks hold 12-byte programs and its requests 32-bit offsets; both are translated for the PS4 code ([PS4 and PC layouts](../resources/ps4-and-pc.md)). The PC archives also hold 90,483 entries of a type id that no class in the PS4 ELF has: the id is the name hash of `rSoundSourceMSADPCM`, the PC's sound format (resource census, 2026-11-28).
