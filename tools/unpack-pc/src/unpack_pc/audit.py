"""Audit every saved function of a Season 2 expanded analysis on a disposable IDA copy."""

import csv
import re
from collections import Counter
from pathlib import Path
from tempfile import TemporaryDirectory


def write_report(output, starts, rows):
    """Stream one result per saved address. Publish only a complete, ordered report."""
    stats = Counter()
    with TemporaryDirectory(dir=output.parent) as tmp:
        staged = Path(tmp) / output.name
        with staged.open('x', encoding='utf-8', newline='') as stream:
            writer = csv.writer(stream)
            writer.writerow(['entry_va', 'status', 'targets', 'error'])
            for expected, row in zip(starts, rows, strict=True):
                address, status, targets, error = row
                if address != expected or status not in {'no-jumpout', 'jumpout', 'unavailable'}:
                    raise ValueError(f'invalid audit result at {expected:#x}')
                stats[status] += 1
                writer.writerow([hex(address), status, targets, error])
        staged.rename(output)
    print(len(starts), 'saved starts reviewed', dict(stats))


def audit(index, output):
    import ida_auto
    import ida_funcs
    import ida_hexrays as hr
    import ida_nalt

    ida_auto.enable_auto(False)
    if ida_nalt.retrieve_input_file_sha256().hex() != index['sha256']:
        raise ValueError('wrong database input')
    # The decompiler can add functions, even with auto-analysis disabled.
    starts = tuple(ida_funcs.get_func_ea_by_num(i) for i in range(ida_funcs.get_func_qty()))
    if sorted(set(starts)) != list(starts):
        raise ValueError('expected unique ordered starts')
    if not hr.init_hexrays_plugin():
        raise RuntimeError('Hex-Rays unavailable')
    write_report(output, starts, decompile(starts))


def decompile(starts):
    import ida_funcs
    import ida_hexrays as hr

    flags = hr.DECOMP_NO_CACHE | hr.DECOMP_NO_WAIT | hr.DECOMP_GXREFS_NOUPD
    for i, ea in enumerate(starts):
        if i % 2500 == 0:
            print(i, 'of', len(starts), hex(ea), flush=True)
        text = error = ''
        try:
            failure = hr.hexrays_failure_t()
            if ida_funcs.get_func_start(ea) != ea:
                error = 'entry changed during review'
            else:
                func = hr.decompile(ea, failure, flags)
                if func and func.entry_ea == ea:
                    text = str(func)
                else:
                    error = failure.desc() if not func else 'different entry'
        except (RuntimeError, hr.DecompilationFailure) as exc:
            error = str(exc)
        jumps = re.findall(r'JUMPOUT\(([^)]*)\)', text)
        status = 'jumpout' if jumps else 'no-jumpout' if text else 'unavailable'
        yield ea, status, ' '.join(jumps), error
