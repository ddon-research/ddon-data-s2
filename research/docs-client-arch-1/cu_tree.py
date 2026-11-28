"""Count the ELF's compile units by source directory (list only, writes no page).

Input: the dump set's `dwarf/dwarf-source-files.derived.tsv` (cu_offset, name, comp_dir).
Output (stdout): units per comp_dir, then per first and second path component of name,
with up to 12 example file stems each.
Run: python -X utf8 -I cu_tree.py <tsv>
"""
import collections
import sys

path = sys.argv[1]
by_dir = collections.Counter()
lvl1 = collections.Counter()
lvl2 = collections.Counter()
examples = collections.defaultdict(list)
with open(path, encoding="utf-8") as f:
    next(f)
    for line in f:
        _, name, comp = line.rstrip("\n").split("\t")
        by_dir[comp] += 1
        parts = name.replace("\\\\", "/").replace("\\", "/").split("/")
        root = comp.replace("\\\\", "/").split("/")[-1]
        k1 = root + ":" + parts[0] if len(parts) > 1 else root + ":."
        lvl1[k1] += 1
        k2 = root + ":" + "/".join(parts[:2]) if len(parts) > 2 else k1
        lvl2[k2] += 1
        if len(examples[k2]) < 12:
            examples[k2].append(parts[-1])
print("== comp_dir")
for k, v in by_dir.most_common():
    print(v, k)
print("== level 1")
for k, v in sorted(lvl1.items()):
    print(v, k)
print("== level 2")
for k, v in sorted(lvl2.items()):
    print(v, k, " ".join(examples[k]))
