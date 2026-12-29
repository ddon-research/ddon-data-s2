# Archives

How the game finds and loads its resources in bulk: the archives that pack them, the archive lists that let code ask for a resource by a name instead of a path, and the table that swaps a resource for its localised twin. For readers who know the [resource lifecycle](lifecycle.md).

!!! note "Evidence"
    The classes and members are [DWARF](../../reference/glossary.md#dwarf)'s; the reads come from the reconstructed bodies (`rArchive::load` and its streams, `rArchiveListArray::load`, `sArchiveManager::createRes` and `getArchivePath`). The counts are the [PC client](../../reference/glossary.md#pc-client)'s files, build 02030004.

## An archive brings a set

An [rArchive](../../reference/resource-classes/archive-and-container/rArchive.md) packs the resources that belong together, a [stage](../../reference/glossary.md#stage), an enemy or a piece of equipment, so that one load brings all of them. Its header gives the entry count, and its table gives each entry's path, class, packed and unpacked size, quality and offset. Loading the archive walks the table and creates each entry's resource by its class and path, then hands that resource the entry's bytes, inflated from a zlib stream by `DecompressStream`; the archive's progress is the unpacked bytes created so far against their total.

Two kinds of archive exist in this client. 16,923 of the 18,918 are `ARCC`: their table and data are ciphered with Blowfish and read through `CipherStream`, the key supplied to the game from outside through a callback. The other 1,995 are `ARCS`, which hold resource ids instead of resources. The archives are small as a rule (median 3 entries) with a long tail: the largest holds 1,452.

## Asking by name

Code rarely spells a resource's path. It asks the archive manager for a tag and a search name, as the item manager does for the catalogue with the tag `base` and the name `RES_ID_ITEM_PARAM`. `sArchiveManager::createRes(tagName, searchName)` turns both into ids (`convTagId`, `convSearchId`), loads the archive list that holds the tag, finds the node with that search id, and creates the resource by the node's 64-bit resource id. An [rArchiveListArray](../../reference/resource-classes/archive-and-container/rArchiveListArray.md) is that list: tags, each an archive group with the archive's path and its nodes, each node a search id and the resource id it stands for. The game's 128 lists are `ala/ala/00.ala` to `7f.ala`, one per target number a tag converts to, and the manager keeps them in 128 slots (`launcher/ala/ala_launcher` holds the launcher's 128). The same lists answer `getArchivePath(tag)`, which is how code finds the archive to load for a group.

## A language switch

[rLanguageResIDConverter](../../reference/resource-classes/archive-and-container/rLanguageResIDConverter.md) is a table of pairs, a resource's class with the hash of its base-language path and the hash of its localised twin, bucketed by 256 for lookup. The names say it swaps one for the other when the language changes; no use of the table is examined, so the page marks that meaning *[inferred](../../reference/glossary.md#inferred)*.

## Where this connects

- [rArchive](../../reference/resource-classes/archive-and-container/rArchive.md): the format, the cipher and the compression.
- [Equipment parts](equipment-parts.md): an armour archive opened entry by entry.
- [Wrapper formats](wrappers.md): the other containers resources come in.
