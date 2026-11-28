# Lists, per batch-A class, the evidence rows the class pages are written from (list only; writes no page).
import csv, sys

R = 'C:/ddon-dwarf-reconstructor-rust/specs/031-hybrid-reconstruction/research/scripts/'
BATCH = {'stage and map', 'collision and physics', 'model and mesh', 'texture and material', 'archive and container'}

def tsv(path):
    with open(R + path, encoding='utf-8') as f:
        return list(csv.DictReader(f, delimiter='\t'))

cats = tsv('resource-graph-0/categories.tsv')
classes = {r['class']: r for r in tsv('resource-census-0/classes.tsv')}
samples = tsv('resource-graph-0/samples.tsv')
ed = tsv('resource-graph-0/edges-dwarf.tsv')
ef = tsv('resource-graph-0/edges-files.tsv')
alg = tsv('resource-graph-0/algorithms.tsv')
catof = {r['class']: r['category'] for r in cats}

mine = [r for r in cats if r['category'] in BATCH]
mode = sys.argv[1] if len(sys.argv) > 1 else 'full'
if mode == 'list':
    for r in sorted(mine, key=lambda r: (r['category'], r['class'])):
        c = classes.get(r['class'], {})
        print(r['category'], r['class'], r['extension'], c.get('status', 'NOT A ROOT')[:90], sep='\t')
    sys.exit()
only = set(sys.argv[2:])
for r in sorted(mine, key=lambda r: (r['category'], r['class'])):
    k = r['class']
    if only and k not in only:
        continue
    print('=' * 100)
    print('CLASS', k, '|', r['category'], '|', r['rule'], '|', r['dti_chain'], '|', r['main_game_path'])
    c = classes.get(k)
    if c:
        for f, v in c.items():
            if v:
                print('  ', f, ':', v[:400])
    for s in samples:
        if s['class'] == k:
            print('  SAMPLE', s['sample'], s['bytes'], s['kind'], s['folder'])
    for e in ed:
        if e['from'] == k:
            print('  DWARF OUT', e['to'], f"[{catof.get(e['to'], '-')}]", e['kind'], e['witnesses'], e['evidence'][:160])
        if e['to'] == k:
            print('  DWARF IN ', e['from'], f"[{catof.get(e['from'], '-')}]", e['kind'], e['witnesses'], e['evidence'][:160])
    for e in ef:
        if e['from'] == k:
            print('  FILE OUT', e['to'], f"[{catof.get(e['to'], '-')}]", e['kind'], 'path', e['path_refs'], 'dti', e['dti_refs'], 'files', e['files_with_ref'], '/', e['files_sampled'])
        if e['to'] == k:
            print('  FILE IN ', e['from'], f"[{catof.get(e['from'], '-')}]", e['kind'], 'path', e['path_refs'], 'dti', e['dti_refs'], 'files', e['files_with_ref'], '/', e['files_sampled'])
    for a in alg:
        if k in a['class_or_family']:
            print('  ALG', a['class_or_family'], '|', a['algorithm'][:300], '|', a['standard'], '|', a['what_the_client_changes'][:200], '|', a['evidence'][:200], '|', a['pc_vs_ps4'][:200])
