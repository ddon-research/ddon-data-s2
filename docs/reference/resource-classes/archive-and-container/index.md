---
icon: lucide/archive
---

# Archive and container

The classes that hold or list other resources: the archive itself (`rArchive`, the `.arc` files), lists of archives (`rArchiveListArray`) and the converter from language resource ids to resources (`rLanguageResIDConverter`). 3 classes (resource graph, 2026-11-28). The last two name the type ids of more than 100 classes each, so they are listed apart in the graph's category counts.

| Class | Extension | Status | Purpose |
| --- | --- | --- | --- |
| [rArchive](rArchive.md) | `.arc` | Reconstructed | MT's archive: an entry table and zlib data, Blowfish-ciphered on PC |
| [rArchiveListArray](rArchiveListArray.md) | `.ala` | Partial: out of scope (32-bit record tables), would be whole | An index of archives and the resources in them |
| [rLanguageResIDConverter](rLanguageResIDConverter.md) | `.lrc` | Reconstructed | A hash table from resources to their language versions |

Purposes rest on member names unless the page says otherwise.
