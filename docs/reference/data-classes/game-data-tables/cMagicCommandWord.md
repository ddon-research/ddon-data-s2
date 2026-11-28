# `cMagicCommandWord`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `cMagicCommandWord : MtObject` |
| Size | 136 bytes (0x88), a class |
| Header | `recompilation/src/DD_ONLINE/prog/rMagicCommandWord.h` |
| Reached from | [`rMagicCommandWord`](../../resource-classes/game-data-tables/rMagicCommandWord.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x8 | `mWord` | `cMagicCommandWord::unsignedArray` |  | One command word of chanted magic, 32 integers; the extractor names the 15 words (RAGEDAGNI, JUPITERSPAIN, ABHORRENTFOG, EDGEOFGEHENNA, ...), so the integers spell the word the player inputs. *(names: ddon-extractor; the encoding of the integers is not traced)* |

## Where the code reads it

- `allocData` (`shared/rTbl2.cpp`)
- `cMagicCommandWord::MyDTI::newInstance` (`rMagicCommandWord/rMagicCommandWord.cpp`)
- `deleteData` (`shared/rTbl2.cpp`)
- `getData` (`rMagicCommandWord/rMagicCommandWord.cpp`)
- `getDataNum` (`rMagicCommandWord/rMagicCommandWord.cpp`)
- `load` (`rMagicCommandWord/rMagicCommandWord.cpp`)
- `loadCore` (`rMagicCommandWord/rMagicCommandWord.cpp`)
- `rMagicCommandWord::loadData` (`rMagicCommandWord/rMagicCommandWord.cpp`)
- `save` (`derived/rMagicCommandWord.save.cpp`)
- `~rTbl2` (`rMagicCommandWord/rMagicCommandWord.cpp`)

## Related

- Base: `MtObject`
- The resource: [`rMagicCommandWord`](../../resource-classes/game-data-tables/rMagicCommandWord.md)

<!-- data-model:generated end -->
