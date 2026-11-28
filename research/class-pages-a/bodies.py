# Prints, per class, its header path, its class block's members, and its load/save bodies from
# recompilation/src (the export of the golden bundle). List only; writes no page.
import pathlib, re, sys

SRC = pathlib.Path('D:/ddon-data-s2-wt/classes-a/recompilation/src')
FUNCS = ('load', 'loadData', 'loadCore', 'save', 'loadEnd', 'getExt', 'getDataVersion')
files = [p for p in SRC.rglob('*') if p.suffix in ('.h', '.cpp')]
texts = {}

def text(p):
    if p not in texts:
        texts[p] = p.read_text(encoding='utf-8', errors='replace').splitlines()
    return texts[p]

def block(lines, i, limit):
    out, depth, started = [], 0, False
    for line in lines[i:i + 400]:
        out.append(line)
        depth += line.count('{') - line.count('}')
        if '{' in line:
            started = True
        if started and depth <= 0:
            break
    return out[:limit]

for cls in sys.argv[1:]:
    limit = 70
    print('=' * 90, cls)
    head = re.compile(r'^class %s\b[^;]*$' % re.escape(cls))
    for p in files:
        if p.suffix != '.h':
            continue
        lines = text(p)
        for i, l in enumerate(lines):
            if head.match(l):
                print('HEADER', p.relative_to(SRC).as_posix(), i + 1)
                for b in block(lines, i, 90):
                    s = b.strip()
                    if 'offset:' in s or 'DATA_VERSION' in s or 'static const' in s or s.startswith('class ') or 'virtual' in s:
                        print('   ', s[:150])
    for f in FUNCS:
        pat = re.compile(r'^\S.*\b%s::%s\(' % (re.escape(cls), f))
        for p in files:
            lines = text(p)
            for i, l in enumerate(lines):
                if pat.match(l):
                    addr = ''
                    for back in lines[max(0, i - 3):i]:
                        if 'Address' in back:
                            addr = back.strip()
                    print('BODY', f, p.relative_to(SRC).as_posix(), i + 1, addr)
                    for b in block(lines, i, limit if f in ('load', 'loadData', 'loadCore', 'save') else 6):
                        print('   ', b[:160])
