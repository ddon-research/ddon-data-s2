"""Count DD_ONLINE's compile units by subdirectory of prog and by file-name prefix (list only).

Input: the dump set's `dwarf/dwarf-source-files.derived.tsv`.
Output (stdout): units per directory under prog, then per leading lower-case prefix of the
file stem (a, s, c, u, r, n, ...) for each tree (DD_ONLINE prog, XFramework, MT), with examples.
Run: python -X utf8 -I prog_tree.py <tsv>
"""
import collections
import re
import sys

dirs = collections.Counter()
dir_examples = collections.defaultdict(list)
prefix = collections.Counter()
prefix_examples = collections.defaultdict(list)
with open(sys.argv[1], encoding="utf-8") as f:
    next(f)
    for line in f:
        _, name, comp = line.rstrip("\n").split("\t")
        p = name.replace("\\\\", "/").split("/")
        comp_root = comp.replace("\\\\", "/").split("/")[-1]
        stem = p[-1]
        if "prog" in p:
            i = p.index("prog")
            tree = "prog"
            d = "/".join(p[i + 1:-1]) or "."
        else:
            tree = comp_root
            d = "/".join(p[:-1])
        dirs[(tree, d)] += 1
        if len(dir_examples[(tree, d)]) < 15:
            dir_examples[(tree, d)].append(stem)
        m = re.match(r"([a-z]+)[A-Z0-9_]", stem)
        k = (tree, m.group(1) if m else "-")
        prefix[k] += 1
        if len(prefix_examples[k]) < 15:
            prefix_examples[k].append(stem)
print("== directories")
for k, v in sorted(dirs.items()):
    print(v, k[0], k[1], " ".join(dir_examples[k]))
print("== prefixes")
for k, v in sorted(prefix.items()):
    print(v, k[0], k[1], " ".join(prefix_examples[k]))
