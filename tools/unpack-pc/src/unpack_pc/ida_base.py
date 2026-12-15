"""IDA lifecycle for temporary databases in an isolated Python process."""

import hashlib
import json
import shutil
import sys
import tempfile
import time
from contextlib import contextmanager
from pathlib import Path


def set_input_path(path, image):
    import ida_nalt
    import ida_netnode

    path = path.resolve(strict=True)
    if path.name != image.name or path.read_bytes() != image.read_bytes():
        raise ValueError('final input must be the identical PE')
    if ida_nalt.get_input_file_path() == str(path):
        return
    # IDA 9.5 stores the loader path as a NUL-terminated root value.
    node = ida_netnode.netnode('Root Node')
    if (
        node.valstr() != ida_nalt.get_input_file_path()
        or not node.set(str(path).encode('utf-8') + b'\0')
        or ida_nalt.get_input_file_path() != str(path)
    ):
        raise ValueError('failed to record final PE path')


@contextmanager
def database(image, *, create=False):
    import idapro

    with tempfile.TemporaryDirectory(prefix='ddon-ida-read-') as tmp:
        if Path(str(image) + '.id0').exists():
            raise ValueError(f'close the database first: {image}')
        target = image
        if create:
            if any(image.parent.glob(image.name + '.i*')):
                raise ValueError('IDA creation requires a fresh PE')
        else:
            target = Path(tmp) / (image.name + '.i64')
            shutil.copyfile(str(image) + '.i64', target)
        if idapro.open_database(str(target), False) != 0:
            raise RuntimeError(f'IDA could not load {target}')
        save = False
        try:
            import ida_nalt

            actual = ida_nalt.retrieve_input_file_sha256()
            expected = hashlib.sha256(image.read_bytes()).digest()
            if actual != expected:
                raise ValueError(f'IDA input mismatch for {image}: expected {expected.hex()}, got {actual!r}')
            yield
            save = create
        finally:
            idapro.close_database(save)


def summarize(needles):
    import ida_funcs
    import ida_ida
    import ida_nalt
    import idautils

    imports = 0

    def count(_ea, _name, _ordinal):
        nonlocal imports
        imports += 1
        return True

    modules = ida_nalt.get_import_module_qty()
    for module_index in range(modules):
        ida_nalt.enum_import_names(module_index, count)

    found = {needle: [] for needle in needles}
    string_count = 0
    for item in idautils.Strings():
        string_count += 1
        text = str(item)
        for needle, matches in found.items():
            if needle in text and len(matches) < 5:
                matches.append({'address': hex(item.ea), 'text': text[:80]})
    return {
        'functions': ida_funcs.get_func_qty(),
        'import_modules': modules,
        'imports': imports,
        'entry': hex(ida_ida.inf_get_start_ea()),
        'string_count': string_count,
        'strings': found,
    }


def create_db(image, permanent, kind, source):
    start = time.monotonic()
    with database(image, create=True):
        import ida_auto

        if kind == 'game':
            import ida_funcs

            from . import ida_game, ranges

            index = json.loads(Path(str(image) + '.json').read_text(encoding='utf-8'))
            ida_game.seed(index)
            passes = ranges.repair(Path(source).read_bytes(), image.read_bytes(), index)
            result = {'functions': ida_funcs.get_func_qty(), 'range_passes': passes}
        else:
            ida_auto.auto_wait()
            if kind == 'benchmark':
                result = summarize(('uGUIBenchmark', 'sBenchmark', 'rDDOBenchmark', 'Benchmark\\Scene'))
            else:
                result = summarize(('startup-server', 'ddo_launcher', 'exe_version', 'versionlist'))
        set_input_path(permanent, image)
        result.update(
            sha256=hashlib.sha256(image.read_bytes()).hexdigest(), analysis_seconds=round(time.monotonic() - start)
        )
        Path(str(image) + '.report.json').write_text(json.dumps(result, indent=2), encoding='utf-8')


def worker(job):
    """Only the parent orchestrator creates these internal jobs."""
    image = Path(job['image'])
    action = job['action']
    if action == 'create':
        return create_db(image, Path(job['permanent']), job['kind'], job['source'])
    if action == 'launcher':
        from .launcher_review import review

        return review(
            image,
            Path(job['output']),
            exhaustive=job.get('exhaustive', False),
            compare=Path(job['compare']) if job.get('compare') else None,
            unowned=job.get('unowned', False),
        )
    with database(image):
        import ida_auto
        import ida_nalt

        ida_auto.enable_auto(False)
        if action == 'export':
            from .ida_export import export

            return export(Path(job['output']))
        if action == 'verify':
            if ida_nalt.get_input_file_path() != job['permanent']:
                raise ValueError('saved loader path differs from the original PE')
            if job['kind'] == 'game':
                from . import ida_game

                report = Path(str(image) + '.report.json')
                result = json.loads(report.read_text(encoding='utf-8'))
                checks = ida_game.verify(json.loads(Path(str(image) + '.json').read_text(encoding='utf-8')))
                if checks['functions'] != result['functions']:
                    raise ValueError('saved function count differs from repair report')
                result.update(checks)
                report.write_text(json.dumps(result, indent=2), encoding='utf-8')
            return
        from . import audit, review

        index = json.loads(Path(str(image) + '.json').read_text(encoding='utf-8'))
        output = Path(job['output'])
        if action == 'review':
            return review.review(index, image.read_bytes(), output)
        if action == 'audit':
            return audit.audit(index, output)
        raise ValueError('invalid IDA task')


if __name__ == '__main__':
    worker(json.load(sys.stdin))
