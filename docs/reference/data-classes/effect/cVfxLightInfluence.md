# `cVfxLightInfluence`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cVfxLightInfluence : MtObject` |
| Size | 40 bytes (0x28), a class |
| Header | `recompilation/src/DD_ONLINE/prog/sEffectExt.h` |
| Reached from | [`rVfxLightInfluence`](../../resource-classes/effect/rVfxLightInfluence.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mLightIntensity` | `f32` |  | The light intensity of the step, 0 to 5 over the 16 records. *(inferred: the name)* |
| 0xc | `mCustom1` | `f32` |  | A first custom value, 0.07 to 0.99. *(inferred: the name; what it scales is not in the evidence)* |
| 0x10 | `mCustom2` | `f32` |  | A second, 0.1 to 0.98. *(inferred: the name)* |
| 0x14 | `mCustom3` | `f32` |  | A third, 0 to 1. *(inferred: the name)* |
| 0x18 | `mCustom4` | `f32` |  | A fourth, 0.04 to 0.5. *(inferred: the name)* |
| 0x1c | `mCustom6` | `f32` |  | A sixth (the class has no fifth), 0.05 to 0.85. *(inferred: the name)* |
| 0x20 | `mEnv1` | `f32` |  | A first environment value, 0.1 to 0.9. *(inferred: the name)* |
| 0x24 | `mEnv2` | `f32` |  | A second, 0.005 to 0.4. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cVfxLightInfluence` records: 16 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mLightIntensity` | 0x8 | 16 | 15 | `0` | `5` | `5` (2), `0` (1), `0.1` (1) |
| `mCustom1` | 0xc | 16 | 13 | `0.07` | `0.99` | `0.08` (2), `0.5` (2), `0.55` (2) |
| `mCustom2` | 0x10 | 16 | 12 | `0.1` | `0.98` | `0.5` (3), `0.12` (2), `0.45` (2) |
| `mCustom3` | 0x14 | 16 | 13 | `0` | `1` | `0.9` (2), `0.93` (2), `1` (2) |
| `mCustom4` | 0x18 | 16 | 13 | `0.04` | `0.5` | `0.45` (3), `0.4` (2), `0.04` (1) |
| `mCustom6` | 0x1c | 16 | 14 | `0.05` | `0.85` | `0.06` (2), `0.4` (2), `0.05` (1) |
| `mEnv1` | 0x20 | 16 | 13 | `0.1` | `0.9` | `0.16` (3), `0.17` (2), `0.1` (1) |
| `mEnv2` | 0x24 | 16 | 14 | `0.005` | `0.4` | `0.4` (3), `0.005` (1), `0.024` (1) |

## Where the code reads it

- `rVfxLightInfluence::loadData` (`recompilation/src/DD_ONLINE/prog/sEffectExt.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rVfxLightInfluence`, which the export leaves out
- `uEffectExt::setupLightInf` (`recompilation/src/DD_ONLINE/prog/uEffectExt.cpp`)

## Related

- Base: `MtObject`
- The resource class: [`rVfxLightInfluence`](../../resource-classes/effect/rVfxLightInfluence.md)

<!-- data-model:generated end -->

## Sample

A file of [`rVfxLightInfluence`](../../resource-classes/effect/rVfxLightInfluence.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/effect_common/effect/vfxlightinf.eli.json`](/client/02030004-v2/effect_common/effect/vfxlightinf.eli.json).
