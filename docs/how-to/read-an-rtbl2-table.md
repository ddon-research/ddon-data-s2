# Read an rTbl2 table's head

Check that a table file matches its class's version and read its record count, for a class that keeps the default `loadCore` ([rTbl2](../reference/formats/rtbl2.md)). The example is `rAchievement`, [extension](../reference/glossary.md#extension) `.acv`. You need the [PC client](../reference/glossary.md#pc-client)'s files, Python 3 and `rg`.

1. **Find the class's extension and version.** Both are one-line bodies in the class's `.cpp`:

    ```sh
    rg -n -A2 "rAchievement::(getExt|getDataVersion)" recompilation/src/DD_ONLINE/prog/rAchievement.cpp
    ```

    It returns `"acv"` and `2`.

2. **Check whether the class overrides `loadCore`.** If the class's header declares `loadCore`, the bytes after the version follow that class's own body, and step 3's count does not apply:

    ```sh
    rg -n "loadCore" recompilation/src/DD_ONLINE/prog/rAchievement.h
    ```

3. **Read the version and the count.** Both are little-endian `u32`, at 0x0 and 0x4:

    ```python
    import struct
    with open("nativePC/rom/ui/gui_cmn/ui/00_param/achievement.acv", "rb") as f:
        version, count = struct.unpack("<II", f.read(8))
    print(version, count)
    ```

    For this file it prints `2 1318`: version 2, as the class expects, and 1,318 records.

4. **Read the records.** Each record is what the class's `loadData` reads; find its body with `rg -n "rAchievement::loadData" recompilation/src/DD_ONLINE/prog/rAchievement.cpp`. A version that differs from `getDataVersion()` means the game refuses the file.
