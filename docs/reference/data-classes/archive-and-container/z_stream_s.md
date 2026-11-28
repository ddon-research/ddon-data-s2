# `z_stream_s`

<!-- data-model:generated begin -->
## At a glance

| | |
| --- | --- |
| Base chain | `z_stream_s` |
| Size | 112 bytes (0x70), a struct |
| Header | `recompilation/src/ZLIB/1.2.8/zlib.h` |
| Held by | `rArchive::DecompressStream::mZStream` |
| Reached from | [`rArchive`](../../resource-classes/archive-and-container/rArchive.md) |

## Fields

| Offset | Field | Type | Size | Meaning |
| --- | --- | --- | --- | --- |
| 0x0 | `next_in` | `Bytef*` |  |  |
| 0x8 | `avail_in` | `uInt` |  |  |
| 0x10 | `total_in` | `uLong` |  |  |
| 0x18 | `next_out` | `Bytef*` |  |  |
| 0x20 | `avail_out` | `uInt` |  |  |
| 0x28 | `total_out` | `uLong` |  |  |
| 0x30 | `msg` | `char*` |  |  |
| 0x38 | `state` | `internal_state*` |  |  |
| 0x40 | `zalloc` | `alloc_func` |  |  |
| 0x48 | `zfree` | `free_func` |  |  |
| 0x50 | `opaque` | `voidpf` |  |  |
| 0x58 | `data_type` | `int` |  |  |
| 0x60 | `adler` | `uLong` |  |  |
| 0x68 | `reserved` | `uLong` |  |  |

## Where the code reads it

No function outside these classes' own methods names them.

## Related

- The resource: [`rArchive`](../../resource-classes/archive-and-container/rArchive.md)

<!-- data-model:generated end -->
