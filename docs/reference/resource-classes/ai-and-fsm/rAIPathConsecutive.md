---
status: partial
---

# rAIPathConsecutive

A [stage](../../glossary.md#stage)'s grid of path cells for AI movement: a region divided into X by Z cells, with per-cell connection counts *([inferred](../../glossary.md#inferred) from the members' names)*. It is not one of the [census](../../glossary.md#census)'s 291 [roots](../../glossary.md#root); [rStageInfo](../stage-and-map/rStageInfo.md) points to it.

## At a glance

| | |
| --- | --- |
| Version | none recorded; client build 02020005 |
| [Base chain](../../glossary.md#base-chain) | `rAIPathConsecutive : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/XFramework/rAIPathConsecutive.h`](/recompilation/src/XFramework/rAIPathConsecutive.h) |

## Status

!!! warning "Partial"
    Not a census root: the census found no files of this class, so it counts no load or [round trip](../../glossary.md#round-trip). Only the in-memory layout is known.

| | |
| --- | --- |
| In scope | not a root |
| Status | layout only |

## Inner workings

The layout from [DWARF](../../glossary.md#dwarf): `mRegion` (0x70, `MtAABB`), `mDivision` (0x90), `mNumberOfX` (0x94), `mNumberOfZ` (0x98), `mFigure` (0x9c), `mArray` (0xa0), the cell window `mStartX`, `mEndX`, `mStartZ`, `mEndZ` (0xa4 to 0xb0), `mNumberOfResource` (0xb4), three field names `mFieldName0` to `mFieldName2` (0xb8 to 0xc8, `MtString`) and `mpNumberOfConnect` (0xd0, `u16*`).

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rStageInfo](../stage-and-map/rStageInfo.md) | member `mprWayPoint` @0xc0 (`rAIPathConsecutive*`) |

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
