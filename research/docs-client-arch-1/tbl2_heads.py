"""Print the first 16 bytes of one loose file for a few rTbl2 roots (list only).

Reads the census TSV for roots whose load_methods name rTbl2, finds one file with the root's
extension under the PC client's rom folder, and prints u32@0, u32@4 and the size.
Run: python -X utf8 -I tbl2_heads.py <classes.tsv> <rom dir> [count]
"""
import csv
import os
import struct
import sys

tsv, rom = sys.argv[1], sys.argv[2]
count = int(sys.argv[3]) if len(sys.argv) > 3 else 6
rows = [r for r in csv.DictReader(open(tsv, encoding="utf-8"), delimiter="\t") if "rTbl2<" in r["load_methods"]]
want = {r["extension"].lower(): r for r in rows[:count]}
found = {}
for root, _, files in os.walk(rom):
    for name in files:
        ext = name.rsplit(".", 1)[-1].lower()
        if ext in want and ext not in found:
            found[ext] = os.path.join(root, name)
    if len(found) == len(want):
        break
for ext, path in sorted(found.items()):
    data = open(path, "rb").read(16)
    size = os.path.getsize(path)
    u0, u4 = struct.unpack_from("<II", data)
    r = want[ext]
    print(f"{r['root']}\t.{ext}\tu32@0={u0}\tu32@4={u4}\tsize={size}\tversion column: {r['version'][:70]}")
