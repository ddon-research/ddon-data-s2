# `cJointInfo`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cJointInfo : MtObject` |
| Size | 48 bytes (0x30), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rJointInfo.h` |
| Reached from | [`rJointInfo`](../../resource-classes/animation-and-motion/rJointInfo.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mJntNo` | `u16` |  | The model's joint number, 0 to 253. |
| 0xa | `mAttr` | `u16` |  | Attribute bits of the joint, 1 (1,047 records) or 3 (441). *(inferred: the name)* |
| 0xc | `mRadius` | `f32` |  | A radius around the joint, 0 to 1000 world units; 50 and 60 are the commonest. *(inferred: the name)* |
| 0x10 | `mOfsPos` | `MtVector3` | 16 | An offset from the joint. *(inferred: the name)* |
| 0x20 | `mJointInfoID` | `u16` |  | The id the game asks for the joint by, 0 to 18 in each file. *(inferred: the name)* |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cJointInfo` records: 1,488 records in 326 files. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mJntNo` | 0x8 | 1,488 | 98 | `0` | `253` | `2` (219), `4` (203), `13` (77) |
| `mAttr` | 0xa | 1,488 | 2 | `1` | `3` | `1` (1,047), `3` (441) |
| `mRadius` | 0xc | 1,488 | 34 | `0` | `1000` | `60` (200), `50` (199), `30` (168) |
| `mJointInfoID` | 0x20 | 1,488 | 19 | `0` | `18` | `0` (368), `1` (245), `2` (145) |

## Where the code reads it

- `rJointInfo::loadData` (`recompilation/src/DD_ONLINE/prog/rJointInfo.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rJointInfo`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rJointInfo`](../../resource-classes/animation-and-motion/rJointInfo.md)

<!-- data-model:generated end -->

## Sample

A file of [`rJointInfo`](../../resource-classes/animation-and-motion/rJointInfo.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info.json`](/client/02030004-v2/EM/EM010100/obj/em/em010100/params/em010100_jnt.jnt_info.json).
