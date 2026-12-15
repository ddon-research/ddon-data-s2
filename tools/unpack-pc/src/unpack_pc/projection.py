"""Build a static IDA view of the two measured 2.3 OEP dumps. Never launch this derivative.

Run on the verified output of unpack-pc dump. Python packages pefile 2024.8.26 (MIT) and
iced-x86 1.22.0 (MIT). All addresses in the JSON index are virtual addresses.
"""

import hashlib
import json
import re
import struct
import tempfile
from collections import defaultdict
from pathlib import Path

import iced_x86 as ix
import pefile

from . import profiles
from .functions import VIEW_SHA256, apply_views, collect


def relocations(data, directory):
    pos = directory.VirtualAddress
    end = pos + directory.Size
    while pos < end:
        page, size = struct.unpack_from('<II', data, pos)
        if size < 8 or size % 4 or pos + size > end:
            raise ValueError('bad relocation block')
        for (item,) in struct.iter_unpack('<H', data[pos + 8 : pos + size]):
            if item >> 12 == 3:
                yield page + (item & 4095)
            elif item >> 12:
                raise ValueError('unexpected relocation type')
        pos += size


def version_sites(data, base, stop):
    # The switch and the setter must agree with the code we measured on each build.
    matches = list(re.finditer(rb'\x68(....)\x68(....)\xff\x76\x60\xe8(....)', data[:stop], re.DOTALL))
    if len(matches) != 1:
        raise ValueError('ambiguous version request')
    (m,) = matches
    game, launcher, displacement = (int.from_bytes(g, 'little', signed=True) for g in m.groups())
    setter = m.end() + displacement
    switch = m.start() - 0x3E
    if data[switch : switch + 16] != bytes.fromhex('568bf18b462083f8050f87b9000000ff') or data[
        setter + 0x2E : setter + 0x48
    ] != bytes.fromhex('8b84249c0000008987f80200008b8424a00000008987fc020000'):
        raise ValueError('unexpected version data flow')
    sites = {
        'request': switch,
        'setter': setter,
        'worker': setter - 0x3A0,
        'parser': setter - 0x1F30,
        'constructor': setter + 0xF10,
        'match': setter + 0x14E0,
        'update': switch - 0x50,
    }
    if data[sites['match'] : sites['match'] + 14] != bytes.fromhex('8b91f402000033c03b91fc020000'):
        raise ValueError('unexpected comparison')
    return {
        'game': f'{game:08X}',
        'launcher': f'{launcher:08X}',
        'push': base + m.start(),
        'store': base + setter + 0x42,
        'functions': {k: base + v for k, v in sites.items()},
    }


def walk(data, stop, roots):
    # Follow real instruction boundaries. Treat indirect transfers as endpoints.
    seen = bytearray(stop)
    pending = list(roots)
    entries = set(roots)
    ends = set()
    decoder = ix.Decoder(32, bytes(data[:stop]))
    flow = ix.FlowControl
    while pending:
        pos = pending.pop()
        if not 4096 <= pos < stop or seen[pos]:
            continue
        decoder.position = pos
        decoder.ip = pos
        while decoder.can_decode and not seen[decoder.position]:
            i = decoder.decode()
            if i.is_invalid:
                break
            seen[i.ip : i.next_ip] = b'\1' * i.len
            kind = i.flow_control
            if kind in (flow.CALL, flow.CONDITIONAL_BRANCH, flow.UNCONDITIONAL_BRANCH):
                dest = i.near_branch_target
                if 4096 <= dest < stop:
                    pending.append(dest)
                    if kind == flow.CALL and dest % 16 == 0:
                        entries.add(dest)
            if kind in (flow.RETURN, flow.UNCONDITIONAL_BRANCH, flow.INDIRECT_BRANCH):
                ends.add(i.next_ip)
                break
            if kind not in (flow.NEXT, flow.CALL, flow.INDIRECT_CALL, flow.CONDITIONAL_BRANCH):
                break
    return entries, ends, seen


def winmain_view(data, resource, base, blocks):
    """Reconstruct only the displaced game instructions in the two hash-checked IDA views.

    All fragment addresses are VAs in the same build. The other build provides an
    independent check on instruction boundaries, never the bytes or pointer values.
    """
    edits = []
    entry = {'02030004': 0x8D9B20, '02030010': 0x8D9EC0}[resource]

    def read(va, size):
        return bytes(data[va - base : va - base + size])

    def target(va, opcode):
        if read(va, len(opcode)) != opcode:
            raise ValueError(f'wrong WinMain transfer at {va:#x}')
        end = va + len(opcode) + 4
        return end + struct.unpack('<i', read(end - 4, 4))[0]

    def replace(va, original, new, sources):
        old = bytes.fromhex(original)
        if read(va, len(old)) != old or len(old) != len(new):
            raise ValueError(f'wrong WinMain span at {va:#x}')
        data[va - base : va - base + len(old)] = new
        edits.append({'va': va, 'original': old.hex(), 'analysis': new.hex(), 'sources': sources})

    if resource == '02030010':
        # Two same-image fragments bracket the protector path. The second ends
        # with a call followed by a direct return to the first intact instruction.
        site, first, last = 0x8D9F01, 0x21D6F09, 0x351E119
        call = target(last + 7, b'\xe8')
        if target(site, b'\xe9') != first or call != 0x114E480 or target(last + 12, b'\xe9') != site + 22:
            raise ValueError('unexpected WinMain setup boundaries')
        setup = read(first, 10) + read(last, 7) + b'\xe8' + struct.pack('<i', call - (site + 22))
        replace(site, 'e903d08f018d6424048b6c24fc8d642404ff6424fc90', setup, [first, last])
        # The two absolute operands moved with the fragments. Transfer their
        # HIGHLOW fixups to the new locations for IDA and for image rebasing.
        for offset in (4, 11):
            rva = site + offset - base
            blocks[rva & ~4095].append(rva)
        site, branch = 0x8DA115, 0x5AFDB5
        body = read(0x3F3F608, 7) + read(0x9FE6E3, 6)
        original = 'e9ee5466038d642404ff6424fc90c6'
        sources = [0x3F3F608, 0x9FE6E3, branch]
    else:
        site, branch = 0x8D9D50, 0xACBC14
        body = read(0x5D2F96, 5)
        original = 'e94192cfffcc1b'
        sources = [0x5D2F96, branch]

    # The out-of-line JE/JMP pair names both original loop successors.
    exit_va = target(branch, b'\x0f\x84')
    resume = target(branch + 6, b'\xe9')
    if target(site, b'\xe9') != sources[0] or exit_va != entry + 0x288 or resume != site + len(body) + 2:
        raise ValueError('unexpected DL loop successors')
    replace(site, original, body + b'\x74' + struct.pack('b', exit_va - resume), sources)
    return {'entry': entry, 'end': entry + 0x477, 'spans': edits}


def check_functions(data, functions, masked_gaps):
    """Validate all declared ranges, including CALL destinations inside masked gaps."""
    masked = {a for start, size in masked_gaps for a in range(start, start + size)}
    flow = ix.FlowControl
    last_end = None
    for row in functions:
        start, end = row['entry'], row['end']
        if last_end is not None and start < last_end:
            raise ValueError(f'overlapping function at {start:#x}')
        last_end = end
        decoder = ix.Decoder(32, bytes(data[start - 0x400000 : end - 0x400000]), ip=start)
        heads = {}
        operands = set()
        for i in decoder:
            if i.is_invalid:
                raise ValueError(f'invalid instruction at {i.ip:#x}')
            heads[i.ip] = i
            c = decoder.get_constant_offsets(i)
            if c.immediate_size == 4:
                operands.add(i.ip + c.immediate_offset)
            if c.displacement_size == 4:
                operands.add(i.ip + c.displacement_offset)
            if (
                i.flow_control in (flow.CALL, flow.CONDITIONAL_BRANCH, flow.UNCONDITIONAL_BRANCH)
                and i.near_branch_target in masked
            ):
                raise ValueError(f'transfer into a masked gap at {i.ip:#x}')
        for edit in row['spans']:
            if not operands.issuperset(edit['fixups']):
                raise ValueError(f'fixup outside a 32-bit operand at {edit["va"]:#x}')
        pending = [start]
        seen = set()
        while pending:
            address = pending.pop()
            if address in seen:
                continue
            if address not in heads:
                raise ValueError(f'bad continuation from {start:#x} to {address:#x}')
            seen.add(address)
            i = heads[address]
            if (
                i.flow_control in (flow.UNCONDITIONAL_BRANCH, flow.CONDITIONAL_BRANCH)
                and start <= i.near_branch_target < end
            ):
                pending.append(i.near_branch_target)
            if i.flow_control not in (flow.RETURN, flow.UNCONDITIONAL_BRANCH, flow.INDIRECT_BRANCH):
                pending.append(i.next_ip)
        for address in sorted(heads.keys() - seen):
            i = heads[address]
            if not (
                i.mnemonic == ix.Mnemonic.LEA
                and i.op0_register == i.memory_base
                and i.memory_index == ix.Register.NONE
                and i.memory_displacement == 0
            ):
                raise ValueError(f'unreachable instruction at {address:#x}')


def check_winmain(data, pe, view, functions=()):
    """Compare the complete projected body with the common March/May instruction layout."""
    va = view['entry']
    start = va - pe.OPTIONAL_HEADER.ImageBase
    end = start + (view['end'] - va)
    body = data[start:end]
    decoded = list(ix.Decoder(32, bytes(body), ip=va))
    boundaries = {i.ip for i in decoded}
    for i in decoded:
        if i.is_invalid:
            raise ValueError(f'bad WinMain instruction at {i.ip:#x}')
        if (
            i.flow_control in (ix.FlowControl.CONDITIONAL_BRANCH, ix.FlowControl.UNCONDITIONAL_BRANCH)
            and i.near_branch_target not in boundaries
        ):
            raise ValueError(f'WinMain branch escapes the body at {i.ip:#x}')
        if i.flow_control == ix.FlowControl.CALL:
            if i.len != 5:
                raise ValueError(f'unexpected call at {i.ip:#x}')
            body[i.ip - va + 1 : i.next_ip - va] = bytes(4)
    spans = [edit for row in functions for edit in row['spans']]
    fields = {address for edit in spans for address in edit['fixups']}
    touched = {
        address
        for edit in spans
        for address in range(edit['va'] - 3, edit['va'] + len(bytes.fromhex(edit['analysis'])))
    }
    for pos in relocations(data, pe.OPTIONAL_HEADER.DATA_DIRECTORY[5]):
        operand = pos + pe.OPTIONAL_HEADER.ImageBase
        if operand in touched:
            if operand not in fields:
                raise ValueError(f'unexpected relocation in projected span at {operand:#x}')
            fields.remove(operand)
        if start <= pos < end:
            body[pos - start : pos - start + 4] = bytes(4)
    if fields:
        raise ValueError(f'missing relocation in projected span at {min(fields):#x}')
    # Only the absolute operands and direct call displacements vary by build.
    digest = hashlib.sha256(body).hexdigest()
    if digest != 'bf62a3d85602aa966ec5b84aac7bc71ae2a976130ab2161ce23e5d159d6f8478':
        raise ValueError('WinMain layout differs from the verified pair')


def overlap_entries(data, functions):
    """Keep May's four independent entry fragments out of the restored bodies."""
    entries = []
    for site, old, size in [
        (0x45B8C3, 0xA2B4F5, 12),
        (0x88A13B, 0x17ADF79, 14),
        (0x46861C, 0x17AE57D, 62),
        (0xA574B2, 0x17AEF6D, 27),
    ]:
        start = 0x4300000 + len(entries) * 0x100
        raw = data[old - 0x400000 : old - 0x400000 + size]
        original_call = data[site - 0x400000 : site - 0x400000 + 5]
        if original_call != b'\xe8' + struct.pack('<i', old - site - 5) or not any(
            f['entry'] < old and old + size <= f['end'] for f in functions
        ):
            raise ValueError(f'expected overlapping entry at {old:#x}')
        body = bytearray(raw)
        dest = None
        fixups = []
        if size in (12, 14):
            dest = old + size + struct.unpack_from('<i', raw, size - 4)[0]
            if raw[-5] != 0xE9 or dest not in (0x2142B01, 0x32B9F69):
                raise ValueError('unexpected continuation of displaced entry')
            struct.pack_into('<i', body, size - 4, dest - start - size)
        elif size == 62:
            dest = 0x32D2257
            if raw[37:42] != bytes.fromhex('a32aa25200') or raw[-13:] != bytes.fromhex('6857222d038d642404ff6424fc'):
                raise ValueError('unexpected absolute operands of displaced entry')
            fixups = [start + 38]
        elif raw[-1] != 0xC3:
            raise ValueError('unexpected return of displaced entry')
        entries.append(
            {
                'site': site,
                'original_target': old,
                'entry': start,
                'original': raw.hex(),
                'analysis': body.hex(),
                'fixups': fixups,
                'continuation': dest,
                'original_call': original_call.hex(),
            }
        )
    return entries


def append_overlaps(data, pe, entries):
    # Use a virtual address above both complete source images. A contiguous
    # virtual page here could alias real calls into the omitted section.
    rva = 0x4300000 - 0x400000
    header = pe.sections[-1].get_file_offset() + 40
    if any(data[header : header + 40]) or len(data) % 4096:
        raise ValueError('no room for analysis-only overlap section')
    struct.pack_into('<8sIIIIIIHHI', data, header, b'.overlap', 4096, rva, 4096, len(data), 0, 0, 0, 0, 0x60000020)
    struct.pack_into(
        '<H', data, pe.FILE_HEADER.get_field_absolute_offset('NumberOfSections'), pe.FILE_HEADER.NumberOfSections + 1
    )
    for field, value in [('SizeOfImage', rva + 4096), ('SizeOfCode', pe.sections[0].SizeOfRawData + 4096)]:
        struct.pack_into('<I', data, pe.OPTIONAL_HEADER.get_field_absolute_offset(field), value)
    page = bytearray(b'\xcc' * 4096)
    for row in entries:
        pos = row['entry'] - 0x4300000
        code = bytes.fromhex(row['analysis'])
        page[pos : pos + len(code)] = code
        site = row['site'] - 0x400000
        if data[site : site + 5].hex() != row['original_call']:
            raise ValueError('changed original caller')
        struct.pack_into('<i', data, site + 1, row['entry'] - row['site'] - 5)
    data.extend(page)


def project(data, pe, version, resource):
    functions = collect(bytes(data), resource)
    overlaps = overlap_entries(data, functions) if resource == '02030010' else []
    base = pe.OPTIONAL_HEADER.ImageBase
    dirs = pe.OPTIONAL_HEADER.DATA_DIRECTORY
    sections = pe.sections
    stop = sections[1].VirtualAddress
    tail, extra, twins = sections[-3:]
    if (
        base != 0x400000
        or tail.Name.rstrip(b'\0') != b'.reloc'
        or extra.Name.rstrip(b'\0') != b'.text'
        or twins.Name.rstrip(b'\0') != b'.imp2'
        or any(s.VirtualAddress != s.PointerToRawData for s in sections)
    ):
        raise ValueError('unexpected OEP layout')
    split = tail.VirtualAddress
    roots = {v - base for v in version['functions'].values()}
    roots.add(pe.OPTIONAL_HEADER.AddressOfEntryPoint)
    protected = set()
    internal = set()
    blocks = defaultdict(list)
    for src in relocations(data, dirs[5]):
        dst = struct.unpack_from('<I', data, src)[0] - base
        if src < split:
            blocks[src & ~4095].append(src)
        if not 4096 <= dst < stop:
            continue
        if src >= split:
            protected.add(dst)
        else:
            internal.add(dst)
            if stop <= src < split and dst % 16 == 0:
                roots.add(dst)
    entries, ends, seen = walk(data, stop, roots)
    # A gap is masked only if a decoded terminator precedes it, a known aligned entry
    # follows it, a tail relocation points inside it and no visited code or main-image
    # pointer uses it. Keep the original in the companion EXE. This is a projection.
    masks = []
    removed = set()
    for lo in sorted(ends):
        hi = (lo + 15) & ~15
        if hi not in entries or any(seen[lo:hi]) or lo == hi:
            continue
        gap = range(lo, hi)
        if internal.isdisjoint(gap) and not protected.isdisjoint(gap):
            masks.append((base + lo, hi - lo))
            removed.update(gap)
            data[lo:hi] = b'\xcc' * (hi - lo)
    # Apply the local reconstruction after walking the source so unrelated
    # function candidates and gap masks stay identical to the earlier view.
    winmain = winmain_view(data, resource, base, blocks)
    apply_views(data, functions, blocks, removed)
    # Retain both IATs, all program RVAs and the source fixups outside the gaps.
    # Omit the protector's second text section and its references into the game.
    table = bytearray()
    for page, slots in sorted(blocks.items()):
        words = [
            0x3000 | (src & 4095)
            for src in sorted(slots)
            if removed.isdisjoint(range(src, src + 4))
            and struct.unpack_from('<I', data, src)[0] - base < split + 0x3000
        ]
        if words:
            if len(words) % 2:
                words.append(0)
            table.extend(struct.pack(f'<II{len(words)}H', page, 8 + 2 * len(words), *words))
    r = split + 0x3000
    if overlaps:
        (fixup,) = [va - base for row in overlaps for va in row['fixups']]
        table.extend(struct.pack('<IIHH', fixup & ~4095, 12, 0x3000 | (fixup & 4095), 0))
    if r + len(table) > extra.VirtualAddress or dirs[12].VirtualAddress + dirs[12].Size > r:
        raise ValueError('no room for projected relocations')
    data[r : extra.VirtualAddress] = table.ljust(extra.VirtualAddress - r, b'\0')
    struct.pack_into('<II', data, dirs[5].get_file_offset(), r, len(table))
    # Rebase just the appended import section, including its private name tables.
    new, old = extra.VirtualAddress, twins.VirtualAddress
    data[new:] = data[old:]
    for offset in range(new, new + dirs[1].Size, 20):
        (oft,) = struct.unpack_from('<I', data, offset)
        if oft >= old:
            struct.pack_into('<I', data, offset, oft - old + new)
    struct.pack_into('<I', data, dirs[1].get_file_offset(), new)
    h = extra.get_file_offset()
    data[h : h + 40] = data[h + 40 : h + 80]
    data[h + 40 : h + 80] = bytes(40)
    struct.pack_into('<III', data, h + 12, new, twins.SizeOfRawData, new)
    struct.pack_into('<I', data, pe.OPTIONAL_HEADER.get_field_absolute_offset('SizeOfImage'), len(data))
    for s in sections[:-2]:
        flags = 0x60000020 if s == sections[0] else (0xC0000040 if s.Name.startswith(b'.data') else 0x40000040)
        struct.pack_into('<I', data, s.get_file_offset() + 36, flags)
    # IDA skips a section named .reloc when it contains the relocation directory.
    # Separate the import pages or the loader loses both sets of names.
    t = tail.get_file_offset()
    data[h + 40 : h + 80] = data[h : h + 40]
    data[h : h + 40] = data[t : t + 40]
    struct.pack_into('<8sIIII', data, t, b'.imports', r - split, split, r - split, split)
    struct.pack_into('<8sIIII', data, h, b'.reloc', new - r, r, new - r, r)
    code = sections[0].SizeOfRawData
    struct.pack_into(
        '<III', data, pe.OPTIONAL_HEADER.get_field_absolute_offset('SizeOfCode'), code, len(data) - 4096 - code, 0
    )
    struct.pack_into('<I', data, pe.OPTIONAL_HEADER.get_field_absolute_offset('SizeOfHeaders'), 4096)
    if overlaps:
        append_overlaps(data, pe, overlaps)
    return {
        'masked_gaps': masks,
        'entries': sorted(base + x for x in entries),
        'version': version,
        **({'overlaps': overlaps} if overlaps else {}),
        'winmain': winmain,
        'functions': functions,
    }


def imports(pe):
    pe.parse_data_directories(directories=[1])
    return [(e.dll, i.address, i.name, i.ordinal) for e in pe.DIRECTORY_ENTRY_IMPORT for i in e.imports]


def analyze(exe: Path, output: Path, payload: bytes, build: profiles.Build):
    data = bytearray(payload)
    index = Path(str(output) + '.json')
    if output.exists() or index.exists():
        raise FileExistsError('choose a new path for the PE and its index')
    pe = pefile.PE(data=payload, fast_load=True)
    version = version_sites(data, pe.OPTIONAL_HEADER.ImageBase, pe.sections[1].VirtualAddress)
    if version['game'] != build.game_version or version['launcher'] != profiles.LAUNCHER_VERSION:
        raise ValueError('version operands disagree with this build')
    print(version, flush=True)
    report = project(data, pe, version, build.resource)
    report.update(source_path=str(exe.resolve()), source_sha256=build.rebuilt, sha256=hashlib.sha256(data).hexdigest())
    check = pefile.PE(data=bytes(data), fast_load=True)
    check_winmain(data, check, report['winmain'], report['functions'])
    check_functions(data, report['functions'], report['masked_gaps'])
    slots = imports(check)
    print(
        len(check.DIRECTORY_ENTRY_IMPORT),
        'descriptors',
        len(report['entries']),
        'entry candidates',
        len(report['masked_gaps']),
        'gaps',
        sum(n for _, n in report['masked_gaps']),
        'bytes',
    )
    if len(slots) != build.import_slots or slots != imports(pe):
        raise ValueError('incomplete or changed import table')
    if version != version_sites(data, check.OPTIONAL_HEADER.ImageBase, check.sections[1].VirtualAddress):
        raise ValueError('version sites changed')
    if report['sha256'] != VIEW_SHA256[build.resource]:
        raise ValueError('projected code or fixups differ from the checked IDA view')
    # Build both files before publishing either. Windows rename refuses existing targets.
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        staged = Path(tmp) / output.name
        metadata = Path(str(staged) + '.json')
        staged.write_bytes(data)
        metadata.write_text(json.dumps(report, sort_keys=True), encoding='utf-8')
        staged.rename(output)
        try:
            metadata.rename(index)
        except OSError:
            output.unlink()
            raise
