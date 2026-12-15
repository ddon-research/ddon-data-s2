"""Screen a rebuilt DDON launcher with both code sections intact. Requires IDA 9.5 and Hex-Rays."""

import csv
import hashlib
import re
import struct
from collections import Counter, defaultdict
from contextlib import contextmanager
from pathlib import Path

from .capture import Pe


def code_ranges(pe):
    text = [
        range(pe.image_base + va, pe.image_base + va + size)
        for name, va, size, raw, _, _ in pe.sections
        if name == '.text' and raw == va
    ]
    if len(text) != 2 or pe.image_base + pe.entry_rva not in text[0]:
        raise ValueError('expected a rebuilt launcher with two flat code sections')
    return text


def edges(pe, primary, secondary):
    """Check IDA instruction boundaries before attributing direct transfers to an owner."""
    import ida_bytes
    import ida_funcs

    transfers = defaultdict(list)
    calls = set()
    pattern = re.compile(rb'(?=[\xe8\xe9]|\x0f[\x80-\x8f]|\x68....\xc3)', re.DOTALL)
    for match in pattern.finditer(pe.data, primary.start - pe.image_base, primary.stop - pe.image_base):
        pos = match.start()
        site = pe.image_base + pos
        op = pe.data[pos]
        size = 6 if op == 15 else 5
        target = struct.unpack_from('<i', pe.data, pos + size - 4)[0]
        if op != 0x68:
            target += site + size
        if target not in secondary and not (op == 0xE8 and target in primary):
            continue
        if not ida_bytes.is_code(ida_bytes.get_full_flags(site)) or ida_bytes.get_item_size(site) != size:
            continue
        if op == 0x68 and not ida_bytes.is_code(ida_bytes.get_full_flags(site + 5)):
            continue
        if target in primary:
            calls.add(target)
            continue
        owner = ida_funcs.get_func_start(site)
        if owner in primary:
            transfers[owner].append((site, target, 'call' if op == 0xE8 else 'branch'))
    return transfers, calls


def verify_database(pe):
    import ida_bytes
    import ida_ida
    import ida_nalt

    if ida_nalt.retrieve_input_file_sha256() != hashlib.sha256(pe.data).digest():
        raise ValueError('database input hash differs from the launcher image')
    primary, secondary = code_ranges(pe)
    if ida_ida.inf_get_start_ea() != pe.image_base + pe.entry_rva:
        raise ValueError('database entry differs from the launcher image')
    for section in primary, secondary:
        offset = section.start - pe.image_base
        if ida_bytes.get_bytes(section.start, len(section)) != pe.data[offset : offset + len(section)]:
            raise ValueError(f'database code differs from the image at section {section.start:#x}')
    return primary, secondary


def unowned_calls(pe):
    """Find call instructions that no IDA function owns, even outside the decompiled entries."""
    import ida_bytes
    import ida_funcs
    import ida_idaapi
    import ida_xref
    import idautils

    primary, secondary = verify_database(pe)
    calls = set()
    for i in range(ida_funcs.get_func_qty()):
        target = ida_funcs.get_func_ea_by_num(i)
        for ref in idautils.XrefsTo(target, ida_xref.XREF_FAR):
            if ref.type not in (ida_xref.fl_CN, ida_xref.fl_CF):
                continue
            site = ref.frm
            if (
                ida_bytes.is_code(ida_bytes.get_full_flags(site))
                and ida_funcs.get_func_start(site) == ida_idaapi.BADADDR
            ):
                calls.add((site, target))
    rows = [
        (hex(site), hex(target), 'primary' if site in primary else 'secondary' if site in secondary else 'other')
        for site, target in sorted(calls)
    ]
    print(
        len({site for site, _ in calls}),
        'unowned call sites,',
        len({target for _, target in calls}),
        'distinct callees,',
        dict(Counter(r[2] for r in rows)),
    )
    return rows


def screen(pe, *, exhaustive=False):
    import ida_auto
    import ida_funcs
    import ida_hexrays
    import ida_idaapi
    import idautils

    if exhaustive:
        # Hex-Rays can queue new functions while decompiling. Never walk a live ordinal index.
        ida_auto.enable_auto(False)
    primary, secondary = verify_database(pe)
    if not ida_hexrays.init_hexrays_plugin():
        raise RuntimeError('Hex-Rays unavailable')
    transfers, calls = edges(pe, primary, secondary)
    rows = []
    total = 0
    selected = 0

    def snapshot():
        return tuple(ida_funcs.get_func_ea_by_num(i) for i in range(ida_funcs.get_func_qty()))

    if exhaustive:
        original = snapshot()
        if len(set(original)) != len(original):
            raise RuntimeError('duplicate entries in the saved database')
        starts = original
    else:
        starts = idautils.Functions(primary.start, primary.stop)
    for start in starts:
        total += 1
        if exhaustive and total % 2500 == 0:
            print(total, 'entries reached', flush=True)
        chunks = list(idautils.Chunks(start))
        sites = transfers.get(start, [])
        flags = set()
        if start == pe.image_base + pe.entry_rva:
            flags.add('entry')
        if any(lo in secondary for lo, _ in chunks):
            flags.add('split-section')
        if len(chunks) >= 5:
            flags.add('many-chunks')
        if sites:
            flags.update('secondary-' + kind for _, _, kind in sites)
        if (
            (start in primary or start in secondary)
            and pe.read(start - pe.image_base, 1) in (b'\xe9', b'\xeb')
            and chunks
            and chunks[0][1] - start <= 5
        ):
            flags.add('short-jump')
        if not flags and not exhaustive:
            continue
        selected += 1
        error = ''
        try:
            if exhaustive:
                failure = ida_hexrays.hexrays_failure_t()
                flags_hex = ida_hexrays.DECOMP_NO_CACHE | ida_hexrays.DECOMP_NO_WAIT | ida_hexrays.DECOMP_GXREFS_NOUPD
                if ida_funcs.get_func_start(start) != start:
                    func = None
                    error = 'entry changed during review'
                else:
                    func = ida_hexrays.decompile(start, failure, flags_hex)
                    if not func:
                        error = failure.desc()
                    elif func.entry_ea != start:
                        func = None
                        error = 'decompiler returned a different entry'
            else:
                func = ida_hexrays.decompile(start)
            text = str(func) if func else ''
        except (ida_hexrays.DecompilationFailure, RuntimeError) as exc:
            error = str(exc)
            text = ''
        jumps = re.findall(r'JUMPOUT\(([^)]*)\)', text)
        status = 'jumpout' if jumps else ('unavailable' if not text else 'no-jumpout')
        rows.append(
            [
                hex(start),
                status,
                ' '.join(sorted(flags)),
                len(chunks),
                start in calls,
                ' '.join(jumps),
                ' '.join(hex(s) for s, _, _ in sites),
                ' '.join(hex(t) for _, t, _ in sites),
            ]
        )
        if exhaustive:
            section = 'primary' if start in primary else 'secondary' if start in secondary else 'other'
            owners = []
            for dest in jumps:
                owner = (
                    ida_funcs.get_func_start(int(dest, 16))
                    if re.fullmatch(r'0x[0-9a-fA-F]+', dest)
                    else ida_idaapi.BADADDR
                )
                owners.append(hex(owner) if owner != ida_idaapi.BADADDR else '?')
            rows[-1].extend([section, ' '.join(owners), error])
    if exhaustive and snapshot() != original:
        print('IDA changed the live list. Only the original addresses are included.')
    print(
        total,
        'database entries,' if exhaustive else 'primary entries,',
        selected,
        'selected,',
        dict(Counter(r[1] for r in rows)),
    )
    return sorted(rows, key=lambda row: (row[1] != 'jumpout', row[1] != 'unavailable', int(row[0], 16)))


@contextmanager
def private_copy(image):
    from .ida_base import database

    pe = Pe(image.read_bytes())
    code_ranges(pe)
    with database(image):
        yield pe


def peer_bodies(image):
    """Keep only contiguous primary functions at their exact address in the other build."""
    with private_copy(image) as pe:
        import ida_funcs
        import idautils

        primary, _ = verify_database(pe)
        bodies = {}
        for i in range(ida_funcs.get_func_qty()):
            start = ida_funcs.get_func_ea_by_num(i)
            if start in primary:
                spans = list(idautils.Chunks(start))
                if len(spans) == 1 and spans[0][0] == start and spans[0][1] <= primary.stop:
                    bodies[start] = pe.read(start - pe.image_base, spans[0][1] - start)
        return bodies


def missed_entries(pe, bodies):
    """Require a direct near call from a known function and matching bytes, with no owner."""
    import ida_bytes
    import ida_funcs
    import ida_idaapi
    import ida_xref
    import idautils

    primary, _ = verify_database(pe)
    rows = []
    for start, body in sorted(bodies.items()):
        end = start + len(body)
        if start not in primary or end > primary.stop or not body:
            continue
        if ida_funcs.get_func_start(start) != ida_idaapi.BADADDR:
            continue
        if pe.read(start - pe.image_base, len(body)) != body:
            continue
        sites = []
        for ref in idautils.XrefsTo(start, ida_xref.XREF_FAR):
            site = ref.frm
            if (
                ref.type != ida_xref.fl_CN
                or site not in primary
                or ida_funcs.get_func_start(site) == ida_idaapi.BADADDR
                or not ida_bytes.is_code(ida_bytes.get_full_flags(site))
                or ida_bytes.get_item_size(site) != 5
            ):
                continue
            data = pe.read(site - pe.image_base, 5)
            if data[0] == 0xE8 and site + 5 + struct.unpack_from('<i', data, 1)[0] == start:
                sites.append(site)
        if sites and all(ida_funcs.get_func_start(ea) == ida_idaapi.BADADDR for ea in range(start, end)):
            rows.append(
                [
                    hex(start),
                    hex(end),
                    len(body),
                    hex(ida_bytes.get_item_head(start)),
                    ' '.join(hex(site) for site in sorted(sites)),
                    hashlib.sha256(body).hexdigest(),
                ]
            )
    print(len(bodies), 'peer entries,', len(rows), 'unowned exact matches with direct callers')
    return rows


def review(image, output, *, exhaustive=False, compare=None, unowned=False):
    image = image.resolve(strict=True)
    if output.exists() or Path(str(image) + '.id0').exists():
        raise ValueError('choose a new CSV path and close the database')
    if compare and compare.samefile(image):
        raise ValueError('choose the other launcher for comparison')
    bodies = peer_bodies(compare.resolve(strict=True)) if compare else None
    with private_copy(image) as pe:
        if bodies is not None:
            rows = missed_entries(pe, bodies)
        else:
            rows = unowned_calls(pe) if unowned else screen(pe, exhaustive=exhaustive)
    with output.open('x', encoding='utf-8', newline='') as stream:
        writer = csv.writer(stream)
        header = [
            'entry_va',
            'status',
            'screen',
            'ida_chunks',
            'has_primary_call',
            'jumpout_targets',
            'secondary_sites',
            'secondary_targets',
        ]
        if exhaustive:
            header.extend(['section', 'jumpout_owner', 'error'])
        if unowned:
            header = ['site_va', 'callee_va', 'section']
        if compare:
            header = ['entry_va', 'end_exclusive', 'bytes', 'ida_item', 'call_sites', 'body_sha256']
        writer.writerow(header)
        writer.writerows(rows)
