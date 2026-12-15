"""Screen a private game database copy for additional Hex-Rays discontinuities."""

import csv
import re
import struct
from collections import Counter, defaultdict


def candidates(starts, index, chunks_for, data):
    roots = set(index['entries'])
    repaired = {r['entry'] for r in index['functions']} | {index['winmain']['entry']}
    for ea in sorted(starts - repaired):
        if not 0x401000 <= ea < 0x193A000 or ea % 16:
            continue
        chunks = list(chunks_for(ea))
        if not chunks or chunks[0][0] != ea:
            continue
        length = chunks[0][1] - ea
        flags = []
        for lo, hi in chunks:
            end = hi - 0x400000
            if end > len(data):
                continue
            if hi - lo >= 5 and data[end - 5] == 0xE9:
                dest = hi + struct.unpack_from('<i', data, end - 4)[0]
                if 0x1FE2000 <= dest < 0x4300000:
                    flags.append('external-branch')
                elif dest % 16 and abs(dest - ea) > 0x10000:
                    flags.append('distant-unaligned-branch')
            if hi - lo >= 6 and data[end - 6] == 0x68 and data[end - 1] == 0xC3:
                dest = struct.unpack_from('<I', data, end - 5)[0]
                if 0x1FE2000 <= dest < 0x4300000:
                    flags.append('external-push-ret')
        if ea in roots and length <= 5 and data[ea - 0x400000] in (0xE9, 0xEB):
            flags.append('short-entry')
        if len(chunks) >= 5 and ea in roots:
            flags.append('many-chunks')
        if flags:
            yield ea, len(chunks), length, flags[0]


def transfer_edges(data, starts, index):
    """Include calls inside functions, missing fallthroughs and unaligned owners."""
    import ida_bytes
    import ida_funcs

    edges = defaultdict(list)
    cuts = defaultdict(list)
    gaps = {ea for start, n in index['masked_gaps'] for ea in range(start, start + n)}
    masked = defaultdict(list)
    # These two flat images omit the second code section. The lower bound
    # is deliberately conservative. IDA must also report the target unmapped.
    pattern = re.compile(rb'(?=[\xe8\xe9]|\x0f[\x80-\x8f]|\x68....\xc3)', re.DOTALL)
    for match in pattern.finditer(data, 0x1000, 0x153A000):
        pos = match.start()
        site = 0x400000 + pos
        op = data[pos]
        end = pos + 5 + (op == 0x0F)
        imm = struct.unpack_from('<i', data, end - 4)[0]
        dest = imm if op == 0x68 else 0x400000 + end + imm
        if op == 0xE8 and dest in starts and not ida_funcs.func_does_return(dest):
            flags = ida_bytes.get_full_flags(site)
            if ida_bytes.is_code(flags) and ida_bytes.get_item_size(site) == 5:
                owner = ida_funcs.get_func_start(site)
                if owner in starts and ida_funcs.get_func_start(site + 5) == owner:
                    cuts[owner].append((site, dest))
        if dest not in gaps and (not 0x1FE2000 <= dest < 0x4300000 or ida_bytes.is_loaded(dest)):
            continue
        if not ida_bytes.is_code(ida_bytes.get_full_flags(site)) or ida_bytes.get_item_size(site) != end - pos:
            continue
        if op == 0x68 and not ida_bytes.is_code(ida_bytes.get_full_flags(site + 5)):
            continue
        owner = ida_funcs.get_func_start(site)
        if owner in starts:
            if dest in gaps:
                masked[owner].append((site, dest))
            else:
                edges[owner].append((site, op, dest))
    for row in index.get('overlaps', []):
        if row['continuation'] is not None:
            owner = ida_funcs.get_func_start(row['site'])
            if owner in starts:
                edges[owner].append((row['site'], 0xE8, row['continuation']))
    return edges, cuts, masked


def review(index, data, output):
    import ida_bytes
    import ida_funcs
    import ida_hexrays
    import ida_nalt
    import idautils

    if ida_nalt.retrieve_input_file_sha256().hex() != index['sha256']:
        raise ValueError('IDA database input differs from analysis PE')
    if not ida_hexrays.init_hexrays_plugin():
        raise RuntimeError('Hex-Rays unavailable')
    starts = {ida_funcs.get_func_ea_by_num(i) for i in range(ida_funcs.get_func_qty())}
    stats = Counter()
    roots = set(index['entries'])
    edges, cuts, masked = transfer_edges(data, starts, index)
    selected = {a: (count, size, kind) for a, count, size, kind in candidates(starts, index, idautils.Chunks, data)}
    for ea in sorted(edges.keys() | cuts.keys() | masked.keys()):
        if ea in selected:
            continue
        chunks = list(idautils.Chunks(ea))
        kind = 'direct-call' if all(op == 0xE8 for _, op, _ in edges.get(ea, [])) else 'outside-transfer'
        if ea in cuts:
            kind = 'nonreturn-call'
        if ea in masked:
            kind = 'masked-target'
        selected[ea] = len(chunks), chunks[0][1] - ea, kind
    # The original screen relied on aligned IDA starts. A first instruction
    # that IDA treats as a tail call may still lead to an interior fragment.
    for ea in sorted(starts):
        if ea in edges or ea in masked or ea % 16 or not 0x401000 <= ea < 0x193A000:
            continue
        off = ea - 0x400000
        if data[off] != 0xE9:
            continue
        if ida_bytes.get_item_size(ea) != 5:
            continue
        dest = ea + 5 + struct.unpack_from('<i', data, off + 1)[0]
        if dest % 16 and abs(dest - ea) > 0x10000 and 0x401000 <= dest < 0x193A000:
            chunks = list(idautils.Chunks(ea))
            selected[ea] = len(chunks), chunks[0][1] - ea, 'interior-tail'
    rows = []
    for ea, (count, size, kind) in sorted(selected.items()):
        try:
            func = ida_hexrays.decompile(ea)
            code = str(func) if func else ''
        except (ida_hexrays.DecompilationFailure, RuntimeError):
            code = ''
        jumps = re.findall(r'JUMPOUT\(([^)]*)\)', code)
        sites = edges.get(ea, [])
        if ea % 16 and ea not in roots and sites:
            status = 'fragment-owner'
        elif jumps:
            status = 'jumpout'
        elif not code:
            status = 'unavailable'
        elif ea in masked:
            status = 'masked-target'
        elif ea in cuts:
            status = 'nonreturn-call'
        elif sites:
            status = 'outside-call' if all(op == 0xE8 for _, op, _ in sites) else 'outside-transfer'
        elif kind == 'interior-tail':
            status = kind
        else:
            status = 'no jumpout'
        stats[status] += 1
        if status != 'no jumpout':
            rows.append(
                [
                    hex(ea),
                    kind,
                    count,
                    size,
                    status,
                    ' '.join(jumps),
                    ' '.join(hex(site) for site, _, _ in sites),
                    ' '.join(hex(dest) for _, _, dest in sites),
                ]
            )
    for ea in sorted(roots - starts):
        rows.append([hex(ea), 'entry-candidate', 0, 0, 'missing-entry', '', '', ''])
    # Repeated call slots can hide the entire function from IDA. Report
    # only the first aligned slot in a run, and never promote it automatically.
    chains = re.compile(rb'(?=(?:\xe9....){4})', re.DOTALL)
    for match in chains.finditer(data, 0x1000, 0x153A000):
        pos = match.start()
        ea = 0x400000 + pos
        if pos % 16 or data[pos - 5] == 0xE9 or ea in roots or ea in starts or ida_funcs.get_func_start(ea) in starts:
            continue
        targets = [ea + k + 5 + struct.unpack_from('<i', data, pos + k + 1)[0] for k in (0, 5, 10, 15)]
        if all(0x401000 <= t < 0x4300000 for t in targets):
            rows.append([hex(ea), 'repeated-branch', 0, 0, 'unowned-chain', '', '', ''])
    order = [
        'jumpout',
        'outside-transfer',
        'masked-target',
        'nonreturn-call',
        'interior-tail',
        'unowned-chain',
        'unavailable',
        'missing-entry',
        'outside-call',
        'fragment-owner',
    ]
    with output.open('x', encoding='utf-8', newline='') as stream:
        writer = csv.writer(stream)
        writer.writerow(
            [
                'entry_va',
                'screen',
                'ida_chunks',
                'first_chunk_bytes',
                'status',
                'jumpout_targets',
                'outside_sites',
                'outside_targets',
                'nonreturn_sites',
                'nonreturn_targets',
                'masked_sites',
                'masked_targets',
            ]
        )
        for row in sorted(rows, key=lambda row: order.index(row[4])):
            matches = cuts.get(int(row[0], 16), [])
            gaps = masked.get(int(row[0], 16), [])
            writer.writerow(
                [
                    *row,
                    ' '.join(hex(site) for site, _ in matches),
                    ' '.join(hex(dest) for _, dest in matches),
                    ' '.join(hex(site) for site, _ in gaps),
                    ' '.join(hex(dest) for _, dest in gaps),
                ]
            )
    print(
        len(starts),
        'function entries,',
        sum(stats.values()),
        'selected for F5,',
        dict(stats),
        len(roots - starts),
        'missing entries',
    )
