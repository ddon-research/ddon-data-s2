# List an archive's header

Read an `.arc` file's kind, version and entry count, and list an [ARCS](../reference/glossary.md#arcc) file's resource ids ([Archive](../reference/formats/archive.md)). You need the [PC client](../reference/glossary.md#pc-client)'s files and Python 3.

1. **Read the header.** It is 8 bytes: a 4-byte magic, a `u16` version and a `u16` count, little-endian:

    ```python
    import struct
    path = "nativePC/rom/equip_preset_job07/rom/wp/wp302000.arc"
    with open(path, "rb") as f:
        magic, version, num = struct.unpack("<4sHH", f.read(8))
        print(magic, version, num)
    ```

    For this file it prints `b'ARCS' 7 10`. The version is 7 in every archive the game accepts.

2. **For ARCS, list the ids.** The rest of the file is `num` little-endian `u64` ids; continue inside the `with` block:

    ```python
        if magic == b"ARCS":
            for rid in struct.unpack(f"<{num}Q", f.read(8 * num)):
                print(f"0x{rid:016x}")
    ```

    Each id names a resource the game looks up with `sResource::create(u64 id)`.

3. **For ARCC, stop at the header.** The entry table that follows is encrypted. To unpack such an archive, use the [client explorer](https://github.com/ddon-research/ddon-client-explorer/releases/latest), which carries the PC client's key: `ddon-client-explorer extract <archive> <folder>`. The cipher and the table's layout are on the [Archive](../reference/formats/archive.md#entry-record) page.
