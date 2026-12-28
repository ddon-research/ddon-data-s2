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

## Values

Over every file in which the reconstruction's own `load`, run over the client's files, stored `cMagicCommandWord` records: 15 records in 1 file. Generated from the client's files; do not edit by hand.

### Field values

No field holds a printed value.

## Where the code reads it

- `cpChantCommand::requestChantCommand` (`recompilation/src/DD_ONLINE/prog/cpChantCommand.cpp`)
- `rMagicCommandWord::loadData` (`recompilation/src/DD_ONLINE/prog/rMagicCommandWord.cpp`)
- the reconstruction's [derived save](../../glossary.md#derived-save) of `rMagicCommandWord`, which the export leaves out

## Related

- Base: `MtObject`
- The resource class: [`rMagicCommandWord`](../../resource-classes/game-data-tables/rMagicCommandWord.md)

<!-- data-model:generated end -->

## Sample

A file of [`rMagicCommandWord`](../../resource-classes/game-data-tables/rMagicCommandWord.md), the resource class that holds it, as a JSON document of the client's text dump, with the names the client's own tables give its ids and enum values beside them: [`client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw.json`](/client/02030004-v2/job06/obj/pl/pl000000/param/chantcommand/magicword.mcw.json).
