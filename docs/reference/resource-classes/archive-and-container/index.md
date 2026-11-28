---
icon: lucide/archive
---

# Archive and container

The classes that hold or list other resources: the archive itself ([rArchive](../archive-and-container/rArchive.md), the `.arc` files), lists of archives ([rArchiveListArray](../archive-and-container/rArchiveListArray.md)) and the converter from language resource ids to resources ([rLanguageResIDConverter](../archive-and-container/rLanguageResIDConverter.md)). 3 classes ([resource graph](../../glossary.md#resource-graph)). The last two name the type ids of more than 100 classes each, so they are listed apart in the graph's category counts.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rArchive](rArchive.md) | `.arc` | Reconstructed | [MT](../../glossary.md#mt)'s archive: an entry table and zlib data, Blowfish-ciphered on PC |
| [rArchiveListArray](rArchiveListArray.md) | `.ala` | Reconstructed | An index of archives and the resources in them |
| [rLanguageResIDConverter](rLanguageResIDConverter.md) | `.lrc` | Reconstructed | A hash table from resources to their language versions |

Purposes rest on member names unless the page says otherwise.
