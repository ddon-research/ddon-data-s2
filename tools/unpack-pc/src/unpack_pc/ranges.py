"""Recover unowned x86 functions and shared return blocks in new Season 2 IDA databases."""

import hashlib
import re
import struct
from collections import Counter

BASE = 0x400000
# Start VA and number of sorted non-overlapping .text ranges in the playable image.
TABLE = {'02030004': (0x24B02F1, 108371), '02030010': (0x26CD6CD, 108668)}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def decode(body, start, functions, table):
    """Only accept contiguous reachable code with no overlaid instructions."""
    import iced_x86 as ix

    stop = start + len(body)
    pending = [start]
    decoder = ix.Decoder(32, body, ip=start)
    instructions = {}
    seen = bytearray(len(body))
    flow = ix.FlowControl
    terminal = False
    while pending:
        addr = pending.pop()
        if addr in instructions:
            continue
        if not start <= addr < stop:
            return
        decoder.position = addr - start
        decoder.ip = addr
        ins = decoder.decode()
        if ins.is_invalid or any(seen[addr - start : ins.next_ip - start]):
            return
        instructions[addr] = ins.len
        seen[addr - start : ins.next_ip - start] = b'\1' * ins.len
        if ins.flow_control == flow.RETURN:
            if ins.mnemonic != ix.Mnemonic.RET or (ins.op_count and ins.immediate16 % 4):
                return
            terminal = True
            continue
        if ins.flow_control in (flow.CONDITIONAL_BRANCH, flow.UNCONDITIONAL_BRANCH):
            dst = ins.near_branch_target
            if (
                ins.flow_control == flow.UNCONDITIONAL_BRANCH
                and not start <= dst < stop
                and dst in functions
                and dst % 16 == 0
            ):
                terminal = True
                continue
            pending.append(dst)
            if ins.flow_control == flow.UNCONDITIONAL_BRANCH:
                continue
        elif ins.flow_control == flow.CALL:
            if ins.near_branch_target not in functions and ins.near_branch_target not in table:
                return
        elif ins.flow_control not in (flow.NEXT, flow.INDIRECT_CALL):
            return
        pending.append(ins.next_ip)
    if terminal and all(seen[: sum(instructions.values())]):
        return [instructions[a] for a in sorted(instructions)]


def direct_calls(view, limit):
    import ida_bytes
    import ida_funcs

    for match in re.finditer(rb'\xe8', memoryview(view)[:limit]):
        offset = match.start()
        if offset < 4096:
            continue
        site = BASE + offset
        dest = site + 5 + struct.unpack_from('<i', view, offset + 1)[0]
        if (
            BASE + 4096 <= dest < BASE + limit
            and ida_bytes.is_code(ida_bytes.get_full_flags(site))
            and ida_bytes.get_item_size(site) == 5
        ):
            yield site, dest, ida_funcs.get_func_start(site)


def plan(source, view, version, funcs):
    import pefile

    from .projection import relocations

    sections = pefile.PE(data=view, fast_load=True).sections
    limit = sections[0].VirtualAddress + sections[0].Misc_VirtualSize
    start, count = TABLE[version]
    table = {}
    last = 0x1000
    for pos in range(start - BASE, start - BASE + 8 * count, 8):
        rva, size = struct.unpack_from('<II', source, pos)
        if not last <= rva < rva + size <= limit:
            raise ValueError(f'bad table range at {pos:#x}')
        table[BASE + rva] = size
        last = rva + size

    owned = bytearray(limit)
    tails = {}
    branches = []
    for entry, chunks in funcs.items():
        for a, end in chunks:
            if end > BASE + limit:
                continue
            owned[a - BASE : end - BASE] = b'\1' * (end - a)
            if a != entry:
                tails[a] = end
            if end - a >= 5 and view[end - BASE - 5] == 0xE9:
                dest = end + struct.unpack_from('<i', view, end - BASE - 4)[0]
                branches.append((entry, end - 5, dest))
            if end - a >= 2 and view[end - BASE - 2] == 0xEB:
                dest = end + struct.unpack_from('<b', view, end - BASE - 1)[0]
                branches.append((entry, end - 2, dest))
    refs = {}
    pe = pefile.PE(data=source, fast_load=True)
    for k in sorted(relocations(source, pe.OPTIONAL_HEADER.DATA_DIRECTORY[5])):
        if 4096 <= k and k + 4 <= len(view) and source[k : k + 4] == view[k : k + 4]:
            dest = struct.unpack_from('<I', source, k)[0]
            if BASE + 4096 <= dest < BASE + limit and dest % 16 == 0:
                refs.setdefault(dest, ('pointer', BASE + k))
    for site, dest, caller in direct_calls(view, limit):
        if caller in funcs and source[site - BASE : site - BASE + 5] == view[site - BASE : site - BASE + 5]:
            refs[dest] = ('call', site)
    shared = []
    for caller, site, dest in branches:
        width = 2 if view[site - BASE] == 0xEB else 5
        if dest % 16 or source[site - BASE : site - BASE + width] != view[site - BASE : site - BASE + width]:
            continue
        refs[dest] = ('branch', site)
        if dest in tails and (dest, tails[dest]) not in funcs[caller]:
            end = tails[dest]
            body = view[dest - BASE : end - BASE]
            if body != source[dest - BASE : end - BASE]:
                continue
            lengths = decode(body, dest, funcs, table)
            if lengths and sum(lengths) == len(body):
                shared.append([caller, site, dest, end])
    rows = []
    stats = Counter(exact=sum(funcs.get(a) == [(a, a + s)] for a, s in table.items()))
    for a in sorted(refs):
        if a % 16 or not BASE + 4096 <= a < BASE + limit:
            continue
        k = a - BASE
        size = table.get(a)
        if owned[k]:
            continue
        # A table record may include unused bytes after the last reachable RET.
        # Without a record, use the next owner or 8 KiB as a hard upper bound.
        end = min(limit, k + (size or 8192))
        following = owned.find(b'\1', k, end)
        if following >= 0:
            end = following
        body = view[k:end]
        lengths = decode(body, a, funcs, table)
        if not lengths or body[: sum(lengths)] != source[k : k + sum(lengths)]:
            continue
        reason, ref = refs[a]
        if reason == 'pointer' and size is None:
            # Require a registered immediate in an existing instruction.
            if ref >= BASE + limit or not owned[ref - BASE]:
                continue
            reason = 'immediate'
        rows.append([a, size or 0, lengths, reason, ref])
        stats[reason] += 1
    print(version, stats, 'shared', len(shared))
    return rows, shared


def recover(rows, tails, chunks, view):
    import ida_auto
    import ida_bytes as b
    import ida_funcs as f
    import ida_idaapi
    import ida_ua
    import idautils as u

    ida_auto.enable_auto(False)
    starts = set(chunks)

    def check(expected):
        if set(u.Functions()) != expected:
            raise ValueError('function set differs')
        for a in starts:
            if list(u.Chunks(a)) != chunks[a]:
                raise ValueError(f'changed original chunks at {a:#x}')

    def branch(site, dest):
        return (
            b.is_code(b.get_full_flags(site))
            and b.get_item_size(site) in (2, 5)
            and dest in u.CodeRefsFrom(site, False)
        )

    check(starts)
    added, shared, rejected = [], [], []
    for a, bound, lengths, reason, ref in rows:
        end = a + sum(lengths)
        if b.get_bytes(a, end - a) != view[a - BASE : end - BASE] or (bound and sum(lengths) > bound):
            raise ValueError(f'conflict at {a:#x}')
        if reason == 'immediate':
            head = b.get_item_head(ref)
            insn = ida_ua.insn_t()
            if (
                f.get_func_start(head) == ida_idaapi.BADADDR
                or not ida_ua.decode_insn(insn, head)
                or head + insn.size != ref + 4
                or insn.get_canon_mnem() not in ('push', 'mov')
                or not any(op.type == ida_ua.o_imm and op.value == a and op.offb == ref - head for op in insn.ops)
            ):
                rejected.append([a, 'not a registered immediate'])
                continue
        if reason in ('branch', 'call') and not branch(ref, a):
            rejected.append([a, 'reference'])
            continue
        if reason == 'pointer' and b.get_dword(ref) != a:
            rejected.append([a, 'pointer'])
            continue
        first, stop = b.get_item_head(a), b.get_item_end(end - 1)
        # A stray prefix or dead alignment byte can consume the true entry.
        # Reject any overlapping owner, named data or competing incoming edge.
        if (
            a - first > (32 if reason == 'call' else 15)
            or stop - end > 15
            or any(f.get_fchunk(k) for k in range(first, stop))
            or any(
                k != a
                and (
                    b.has_user_name(b.get_full_flags(k))
                    or any(u.DataRefsTo(k))
                    or any(not a <= x < end for x in u.CodeRefsTo(k, False))
                )
                for k in u.Heads(first, stop)
            )
        ):
            rejected.append([a, 'conflicting reference'])
            continue
        if not b.del_items(first, b.DELIT_SIMPLE, stop - first):
            raise ValueError(f'could not reset unowned items at {first:#x}')
        cur = a
        for size in lengths:
            if ida_ua.create_insn(cur) != size:
                raise ValueError(f'decode mismatch at {cur:#x}')
            cur += size
        if not f.add_func(a, end) or list(u.Chunks(a)) != [(a, end)]:
            raise ValueError(f'could not define {a:#x}')
        added.append([a, end, reason, ref, bound])
    for caller, site, a, end in tails:
        if not branch(site, a) or not f.append_func_tail_ea(caller, a, end):
            rejected.append([caller, 'tail'])
            continue
        shared.append([caller, site, a, end])
        parts = chunks[caller]
        parts.append((a, end))
        parts[1:] = sorted(parts[1:])
    check(starts.union(r[0] for r in added))
    ida_auto.enable_auto(True)
    ida_auto.auto_wait()
    ida_auto.enable_auto(False)
    expected = starts.union(r[0] for r in added)
    extra = sorted(set(u.Functions()) - expected)
    check(expected.union(extra))
    for a, end, *_ in added:
        if list(u.Chunks(a)) != [(a, end)]:
            raise ValueError(f'changed recovered chunks at {a:#x}')
    print(len(extra), 'further IDA discoveries')
    print(len(added), 'added,', len(shared), 'shared, skipped', Counter(r[1] for r in rejected))
    return {
        'added': len(added),
        'automatic': len(extra),
        'shared': len(shared),
        'skipped': dict(Counter(r[1] for r in rejected)),
    }


def repair(source, view, index):
    """Plan against the current chunks, then verify every boundary before the next pass."""
    import ida_auto
    import ida_nalt
    import idautils

    from .functions import VIEW_SHA256
    from .profiles import RUNNABLE

    build = RUNNABLE.get(digest(source))
    if not build or build.rebuilt != index['source_sha256'] or digest(view) != VIEW_SHA256[build.resource]:
        raise ValueError('game executable and analysis view do not match')
    if ida_nalt.retrieve_input_file_sha256().hex() != index['sha256']:
        raise ValueError('wrong database input')
    ida_auto.enable_auto(False)
    passes = []
    for number in range(1, 4):
        print(f'Game recovery pass {number}/3', flush=True)
        chunks = {ea: list(idautils.Chunks(ea)) for ea in idautils.Functions()}
        rows, tails = plan(source, view, build.resource, chunks)
        passes.append(recover(rows, tails, chunks, view))
    return passes
