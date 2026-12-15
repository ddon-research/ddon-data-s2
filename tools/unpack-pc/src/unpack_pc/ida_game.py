"""Queue measured entry points and verify game projections in an open IDA database."""

import ida_auto
import ida_funcs
import ida_hexrays
import ida_ida
import ida_nalt
import idautils


def finish_callee(index):
    """Complete only measured May splits in a newly generated database."""
    from .functions import VIEW_SHA256

    if index['sha256'] == VIEW_SHA256['02030010']:
        finish_range(0xA2B4F0, 0xA2B4F6, 0xA2B560, 0xC3)
        finish_range(0x17ADA10, 0x17ADF79, 0x17AE0C3, 0xC2)
        finish_range(0x17AE1B0, 0x17AE580, 0x17AE9BA, 0xC2)
        finish_range(0x17AEDE0, 0x17AEF6D, 0x17AEF8A, 0xC2)


def finish_range(entry, split, end, opcode):
    import ida_bytes

    if list(idautils.Chunks(entry)) != [(entry, split)]:
        return
    # IDA sometimes stops after a single MOV even though the entire rest of
    # the body is decoded, unowned and reachable. Never take another chunk.
    cursor = split
    while cursor < end:
        if not ida_bytes.is_code(ida_bytes.get_full_flags(cursor)) or ida_funcs.get_fchunk(cursor) is not None:
            return
        cursor = ida_bytes.get_item_end(cursor)
    ret = end - (1 if opcode == 0xC3 else 3)
    if cursor == end and ida_bytes.get_byte(ret) == opcode and ida_funcs.set_func_end(entry, end):
        ida_auto.auto_wait()


def seed(index):
    winmain = index.get('winmain')
    if ida_nalt.get_import_module_qty() != 46:
        raise ValueError('IDA did not load both sets of import descriptors')
    for ea in index['version']['functions'].values():
        ida_auto.auto_make_proc(ea)
    if winmain:
        ida_auto.auto_make_proc(winmain['entry'])
    for view in reversed(index.get('functions', [])):
        ida_auto.auto_make_proc(view['entry'])
    for ea in index['entries']:
        ida_auto.auto_make_proc(ea)
    print('queued', len(index['entries']), flush=True)
    ida_auto.auto_wait()
    finish_callee(index)
    print('analyzed', ida_funcs.get_func_qty(), flush=True)


def verify(index):
    winmain = index.get('winmain')
    names = []
    for k in range(ida_nalt.get_import_module_qty()):
        ida_nalt.enum_import_names(k, lambda ea, name, ordinal: names.append(ea) is None)
    starts = {ida_funcs.get_func_ea_by_num(i) for i in range(ida_funcs.get_func_qty())}
    result = {
        'sha256': index['sha256'],
        'functions': len(starts),
        'imports': len(names),
        'candidates': len(index['entries']),
        'recognized_candidates': len(starts.intersection(index['entries'])),
        'oep': hex(ida_ida.inf_get_start_ea()),
        'version': {},
    }
    hr = ida_hexrays.init_hexrays_plugin()
    if not hr:
        raise RuntimeError('Hex-Rays unavailable')
    if 'functions' in index:
        checks = []
        for row in index['functions']:
            ea = row['entry']
            chunks = list(idautils.Chunks(ea))
            record = {
                'entry': hex(ea),
                'recognized': ea in starts,
                'chunks': [[hex(a), hex(b)] for a, b in chunks],
                'contiguous': chunks == [(ea, row['end'])],
                'jumpouts': None,
            }
            if hr and ea in starts:
                try:
                    listing = ida_hexrays.decompile(ea)
                    if listing:
                        text = str(listing)
                        record.update(jumpouts=text.count('JUMPOUT('), pseudocode_lines=len(text.splitlines()))
                except (ida_hexrays.DecompilationFailure, RuntimeError) as exc:
                    record['error'] = str(exc)
            checks.append(record)
        result['function_checks'] = checks
    if winmain:
        start_ea, end_ea = winmain['entry'], winmain['end']
        chunks = list(idautils.Chunks(start_ea))
        summary = {
            'entry': hex(start_ea),
            'chunks': [[hex(a), hex(b)] for a, b in chunks],
            'contiguous': chunks == [(start_ea, end_ea)],
            'jumpouts': None,
        }
        if hr and start_ea in starts:
            try:
                func = ida_hexrays.decompile(start_ea)
                if func:
                    listing = str(func)
                    summary.update(jumpouts=listing.count('JUMPOUT('), pseudocode_lines=len(listing.splitlines()))
            except (ida_hexrays.DecompilationFailure, RuntimeError, OSError) as exc:
                summary['error'] = str(exc)
        result['winmain'] = summary
        print('WinMain', summary, flush=True)
    for label, ea in index['version']['functions'].items():
        info = {
            'entry': hex(ea),
            'recognized': ea in starts,
            'callers': [hex(i) for i in idautils.CodeRefsTo(ea, False)],
        }
        if hr and info['recognized']:
            try:
                code = ida_hexrays.decompile(ea)
                if code:
                    info['pseudocode_lines'] = len(str(code).splitlines())
            except (ida_hexrays.DecompilationFailure, RuntimeError, OSError) as e:
                info['error'] = str(e)
        result['version'][label] = info
    if winmain and (not summary['contiguous'] or (hr and summary['jumpouts'] != 0)):
        raise ValueError('WinMain verification failed')
    if any(not r['contiguous'] or (hr and r['jumpouts'] != 0) for r in result.get('function_checks', [])):
        raise ValueError('Function verification failed')
    return result
