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
| 0x0 | `next_in` | `Bytef*` |  | The next input byte (zlib's `z_stream`, `zlib.h`). |
| 0x8 | `avail_in` | `uInt` |  | The bytes available at `next_in` (`zlib.h`). |
| 0x10 | `total_in` | `uLong` |  | The input bytes read so far (`zlib.h`). |
| 0x18 | `next_out` | `Bytef*` |  | Where the next output byte goes (`zlib.h`). |
| 0x20 | `avail_out` | `uInt` |  | The space left at `next_out` (`zlib.h`). |
| 0x28 | `total_out` | `uLong` |  | The bytes written so far (`zlib.h`). |
| 0x30 | `msg` | `char*` |  | The last error message, or null (`zlib.h`). |
| 0x38 | `state` | `internal_state*` |  | zlib's internal state (`zlib.h`). |
| 0x40 | `zalloc` | `alloc_func` |  | The allocation callback (`zlib.h`). |
| 0x48 | `zfree` | `free_func` |  | The free callback (`zlib.h`). |
| 0x50 | `opaque` | `voidpf` |  | The private value passed to the callbacks (`zlib.h`). |
| 0x58 | `data_type` | `int` |  | A guess at the data's type, text or binary (`zlib.h`). |
| 0x60 | `adler` | `uLong` |  | The Adler-32 of the data so far (`zlib.h`). |
| 0x68 | `reserved` | `uLong` |  | Reserved for later use (`zlib.h`). |

## Values

The reconstruction's own `load` ran over 18,918 files of the resource classes that hold `z_stream_s`; no value of `z_stream_s` is recorded from them. Generated from the client's files; do not edit by hand.

## Where the code reads it

- `rArchive::DecompressStream::read` (`recompilation/src/XFramework/rArchive.cpp`)
- `sResource::DecompressStream::DecompressStream` (`recompilation/src/XFramework/sResource.cpp`)
- `sResource::DecompressStream::read` (`recompilation/src/XFramework/sResource.cpp`)
- `sResource::DecompressStream::~DecompressStream` (`recompilation/src/XFramework/sResource.cpp`)

## Related

- The resource class: [`rArchive`](../../resource-classes/archive-and-container/rArchive.md)

<!-- data-model:generated end -->

## Sample

No sample: `z_stream_s` is zlib's state while an archive's entry is inflated, and no file holds it.
