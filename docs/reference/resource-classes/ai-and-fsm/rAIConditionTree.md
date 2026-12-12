---
status: partial
---

# rAIConditionTree

The conditions an [rAIFSM](rAIFSM.md)'s links test: a list of trees whose nodes compare variables and constants (integer, 64-bit, float, double, enum) *([inferred](../../glossary.md#inferred) from the node classes' names and members)*. It is not one of the [census](../../glossary.md#census)'s 291 [roots](../../glossary.md#root): it lives inside `.fsm` files.

## At a glance

| | |
| --- | --- |
| Extension | `.cdt` (`rAIConditionTree::getExt`) |
| Version | none recorded; client build 02020005 |
| [DTI](../../glossary.md#dti) id | `0x785e6622` (found in 23 of 24 sampled `.fsm`; it matches the DTI rule below) |
| [Base chain](../../glossary.md#base-chain) | `rAIConditionTree : cResource : MtObject` |
| Category | [AI and FSM](index.md) |
| Header | [`recompilation/src/XFramework/rAIConditionTree.h`](/recompilation/src/XFramework/rAIConditionTree.h) |

## Status

!!! warning "Partial"
    Not a census root: no `.cdt` file stands on its own, so the census counts no files, load or [round trip](../../glossary.md#round-trip) for it. Its data loads and round-trips as part of [rAIFSM](rAIFSM.md).

| | |
| --- | --- |
| In scope | not a root (embedded in `.fsm`) |
| Status | covered through rAIFSM |

## Inner workings

The tree list is `mpTreeList` (0x78, `TreeInfo**`). Each node class derives from `rAIConditionTreeNode` (`mChildNum` at 0x8, `mpChildList` at 0x10, `mChildListXml` at 0x18); the leaves hold a variable (`VariableInfo`, with an optional index variable and enum index) or a constant `mValue` of type `s32`, `s64`, `f32`, `f64` or `nAI::EnumProp`. Inside an `.fsm` the tree is one of the [XFS](../../formats/xfs.md) objects `rAIFSM::load` deserializes.

## References

| Direction | Class | Kind |
| --- | --- | --- |
| loaded or held by | [rAIFSM](rAIFSM.md) | member `mpConditionTree` @0x80; DTI embedded in 23 of 24 sampled `.fsm` |

## Algorithms

The DTI id is the class name's CRC-32 with the final inversion left out (JAMCRC), masked to 31 bits; for this name it gives `0x785e6622`, the id found in the files.

## Sample files

The PC client's archives hold no file of this class, so its text dump has no sample document.
