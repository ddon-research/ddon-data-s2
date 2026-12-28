# `cMotionFilter`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMotionFilter : MtObject` |
| Size | 24 bytes (0x18), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMotionFilter.h` |
| Reached from | [`rMotionFilter`](../../resource-classes/animation-and-motion/rMotionFilter.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mMin` | `f32` |  | The blend at the lowest end, where the model's man-woman rate is -1: -1, -1 and -0.25 in the three records (`cpMotionFilter::update`). |
| 0xc | `mMiddle` | `f32` |  | The blend at a rate of 0: 0, 0 and -0.5. |
| 0x10 | `mMax` | `f32` |  | The blend at a rate of 1: 0.5, 0.5 and 0.25. Values between are interpolated. |

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cMotionFilter` records: 3 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

| Field | Offset | Values | Distinct | Least | Greatest | Commonest |
| --- | --- | --- | --- | --- | --- | --- |
| `mMin` | 0x8 | 3 | 2 | `-1` | `-0.25` | `-1` (2), `-0.25` (1) |
| `mMiddle` | 0xc | 3 | 2 | `-0.5` | `0` | `0` (2), `-0.5` (1) |
| `mMax` | 0x10 | 3 | 2 | `0.25` | `0.5` | `0.5` (2), `0.25` (1) |

## Where the code reads it

- `cpMotionFilter::update` (`recompilation/src/DD_ONLINE/prog/cpMotionFilter.cpp`)
- `rMotionFilter::loadData` (`recompilation/src/DD_ONLINE/prog/rMotionFilter.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMotionFilter`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rMotionFilter`](../../resource-classes/animation-and-motion/rMotionFilter.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMotionFilter`](../../resource-classes/animation-and-motion/rMotionFilter.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter.json`](/client/02030004-v2/Human/obj/pl/pl000000/param/etc/motion_filter.mot_filter.json).
