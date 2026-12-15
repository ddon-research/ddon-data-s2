"""Static IDA evidence from the verified, isolated database opened by ida_base."""

import hashlib
import json
import struct
from collections import Counter

import iced_x86 as ix

from .tables import escaped, metadata, table


def functions(out):
    import ida_bytes
    import ida_funcs
    import idautils
    import idc

    count = ida_funcs.get_func_qty()
    noreturn = set()
    with (
        table(out, 'functions.tsv.zst', 'entry name flags frame_bytes saved_bytes arg_bytes noreturn type') as write,
        table(out, 'chunks.tsv.zst', 'entry start end_exclusive sha256') as chunk,
    ):
        for i in range(count):
            f = ida_funcs.getn_func(i)
            ea = f.start_ea
            nr = bool(f.flags & ida_funcs.FUNC_NORET)
            if nr:
                noreturn.add(ea)
            name = escaped(ida_funcs.get_func_name(ea))
            signature = escaped(idc.get_type(ea) or '')
            write(f'{ea:#x}\t{name}\t{f.flags:#x}\t{f.frsize}\t{f.frregs}\t{f.argsize}\t{int(nr)}\t{signature}\n')
            for start, end in idautils.Chunks(ea):
                digest = hashlib.sha256(ida_bytes.get_bytes(start, end - start)).hexdigest()
                chunk(f'{ea:#x}\t{start:#x}\t{end:#x}\t{digest}\n')
    return count, noreturn


def symbols(out):
    import ida_name
    import idautils
    import idc

    with table(out, 'names.tsv.zst', 'va name demangled') as write:
        for ea, name in idautils.Names():
            demangled = ida_name.demangle_name(name, idc.get_inf_attr(idc.INF_SHORT_DN)) if name.startswith('?') else ''
            write(f'{ea:#x}\t{escaped(name)}\t{escaped(demangled or "")}\n')
    with table(out, 'strings.tsv.zst', 'va length type text') as write:
        for s in idautils.Strings():
            write(f'{s.ea:#x}\t{s.length}\t{s.strtype}\t{escaped(s)}\n')


def switch(ea, info):
    import ida_xref

    cases = ida_xref.calc_switch_cases(ea, info)
    return dict(
        jump=hex(ea),
        table=hex(info.jumps),
        element_size=info.get_jtable_element_size(),
        entries=info.get_jtable_size(),
        default=hex(info.defjump) if info.has_default() else None,
        cases=None
        if cases is None
        else [[hex(target), list(values)] for target, values in zip(cases.targets, cases.cases, strict=True)],
    )


def waited_x87(raw, ea):
    """IDA folds WAIT into a waiting x87 form. Require two complete, strict decodes."""
    if not raw.startswith(b'\x9b'):
        return None
    decoder = ix.Decoder(32, raw, ip=ea)
    if decoder.decode().code != ix.Code.WAIT:
        return None
    op = decoder.decode()
    if decoder.can_decode or op.code not in (
        ix.Code.FNSTSW_AX,
        ix.Code.FNSTSW_M2BYTE,
        ix.Code.FNSTCW_M2BYTE,
        ix.Code.FNSAVE_M94BYTE,
        ix.Code.FNSAVE_M108BYTE,
    ):
        return None
    return op


def review_site(ea, raw, paired, write):
    """Record IDA's interpretation and contrary evidence without changing the database."""
    import ida_bytes
    import ida_funcs
    import ida_idaapi
    import ida_lines
    import ida_segment
    import idautils

    def targets_in_text():
        if ea % 4 or section != '.rdata':
            return False
        data = ida_bytes.get_bytes(ea - 16, 36)
        if not data:
            return False
        return all(
            not t % 16 and (seg := ida_segment.getseg(t)) and ida_segment.get_segm_name(seg) == '.text'
            for t in struct.unpack('<9I', data)
        )

    section = ida_segment.get_segm_name(ida_segment.getseg(ea))
    owner = ida_funcs.get_func_start(ea)
    function = hex(owner) if owner != ida_idaapi.BADADDR else ''
    code = list(idautils.CodeRefsTo(ea, False))
    data = list(idautils.DataRefsTo(ea))
    flow = ida_bytes.is_flow(ida_bytes.get_flags(ea))
    line = ida_lines.tag_remove(ida_lines.generate_disasm_line(ea, 0) or '').split(';')[0]
    label = 'unresolved'
    if paired:
        label = 'wait-x87'
    elif not code and not function:
        if section == '.rsrc':
            label = 'resource-section'
        elif targets_in_text():
            label = 'pointer-table-candidate'
        elif data and not flow:
            label = 'data-reference'
        else:
            prev = ida_funcs.fchunk_info_t()
            nxt = ida_funcs.fchunk_info_t()
            if (
                ida_funcs.get_prev_fchunk_info(prev, ea)
                and ida_funcs.get_next_fchunk_info(nxt, ea)
                and prev.end_ea <= ea
                and ea + len(raw) <= nxt.start_ea
                and nxt.start_ea - prev.end_ea <= 16
            ):
                gap = range(prev.end_ea, nxt.start_ea)
                if not any(src not in gap for addr in gap for src in idautils.CodeRefsTo(addr, True)):
                    label = 'gap-candidate'

    def addresses(items):
        return ','.join(map(hex, items))

    write(
        f'{ea:#x}\t{raw.hex()}\t{label}\t{section}\t{function}\t{int(flow)}\t{addresses(code)}\t{addresses(data)}\t{escaped(" ".join(line.split()))}\n'
    )
    return label


def listing(out, noreturn):
    import ida_bytes
    import ida_nalt
    import ida_xref
    import idautils

    fmt = ix.Formatter(ix.FormatterSyntax.INTEL)
    factory = ix.InstructionInfoFactory()
    access = {v: k for k, v in vars(ix.OpAccess).items() if k.isupper()}
    registers = {
        (r, a): fmt.format_register(r) + '=' + label
        for k, r in vars(ix.Register).items()
        if k.isupper()
        for a, label in access.items()
    }
    refs = ida_xref.xrefblk_t()
    calls = {ida_xref.fl_CN, ida_xref.fl_CF}
    counts = dict(instructions=0, decode_mismatches=0, xrefs=0, switches=0)
    reviewed = Counter()
    with (
        table(
            out, 'decode-review.tsv', 'va bytes class segment function fallthrough code_from data_from ida_text'
        ) as review,
        table(out, 'instructions.tsv.zst', 'va bytes intel register_access') as asm,
        table(out, 'xrefs.tsv.zst', 'from_va to_va kind type noreturn_call') as xref,
        (out / 'switches.jsonl').open('w', encoding='utf-8', newline='\n') as switches,
    ):
        for ea in idautils.Heads():
            more = refs.first_from(ea, ida_xref.XREF_NOFLOW)
            while more:
                target, kind = refs.to, refs.type
                code = refs.iscode
                nr = code and kind in calls and target in noreturn
                xref(f'{ea:#x}\t{target:#x}\t{"code" if code else "data"}\t{kind}\t{int(nr)}\n')
                counts['xrefs'] += 1
                more = refs.next_from()
            if not ida_bytes.is_code(ida_bytes.get_flags(ea)):
                continue
            raw = ida_bytes.get_bytes(ea, ida_bytes.get_item_size(ea))
            insn = ix.Decoder(32, raw, ip=ea).decode()
            prefix = ''
            if insn.is_invalid or insn.len != len(raw):
                insn = waited_x87(raw, ea)
                reviewed[review_site(ea, raw, insn is not None, review)] += 1
                prefix = 'wait | '
            if insn is None:
                counts['decode_mismatches'] += 1
                text = usage = '?'
            else:
                text = prefix + fmt.format(insn)
                usage = ','.join(registers[r.register, r.access] for r in factory.info(insn).used_registers())
            asm(f'{ea:#x}\t{raw.hex()}\t{text}\t{usage}\n')
            counts['instructions'] += 1
            info = ida_nalt.get_switch_info(ea)
            if info is not None:
                switches.write(json.dumps(switch(ea, info), sort_keys=True) + '\n')
                counts['switches'] += 1
    return dict(counts, decode_review=dict(reviewed))


def export(out):
    import ida_ida
    import ida_nalt
    import idaapi

    if not ida_ida.inf_is_32bit_exactly():
        raise ValueError('expected a 32-bit database')
    count, noreturn = functions(out)
    symbols(out)
    print(out.parent.name, count, 'functions, exporting instructions and references', flush=True)
    stats = listing(out, noreturn)
    stats.update(
        ida=idaapi.get_kernel_version(),
        entry=hex(ida_ida.inf_get_start_ea()),
        input_sha256=ida_nalt.retrieve_input_file_sha256().hex(),
        functions=count,
        noreturn=len(noreturn),
    )
    metadata(out / 'summary.json', stats)
    print(out.parent.name, stats, flush=True)
