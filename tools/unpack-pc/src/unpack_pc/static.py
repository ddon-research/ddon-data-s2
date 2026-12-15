"""Reproducible, offline PE and IDA tables for the preserved PC builds."""

import json
import platform
import shutil
import tempfile
from bisect import bisect_right
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from importlib.metadata import version
from pathlib import Path

from . import database, pe_export, profiles
from .tables import ZSTD_LEVEL, metadata, sha, table, zstd

# Directory below pe-dumps -> (expected image identity, path relative to the source root).
_S1 = Path('PC_DDON_01010004_2015_10_15')
SETS = {
    'Benchmark': {'': ('benchmark', 'PC_DDON_Benchmark/Benchmark.pe')},
    '01010004': {
        'game': ('game-01010004', _S1 / 'DDO_v1.1.0_unpacked.exe'),
        'launcher': ('launcher-1.1', _S1 / 'launcher/ddo_launcher.pe'),
        'boot': ('boot-01010004', _S1 / 'boot/ddo_boot.pe'),
    },
    **{
        v: {
            'game': (f'game-{v}', f'{v}/expanded/{v}.expanded.pe'),
            'boot': (f'boot-{v}', f'{v}/boot/ddo_boot.pe'),
        }
        for v in (build.resource for build in profiles.BUILDS)
    },
    'Launchers': {
        '__ddo_launcher': ('launcher-2.2', 'launchers/2.2/__ddo_launcher.unpacked.pe'),
        'ddo_launcher': ('launcher-2.3', 'launchers/2.3/ddo_launcher.unpacked.pe'),
    },
}


def export_one(root, out, key, image):
    paths = {'analysis': image, 'database': Path(str(image) + '.i64')}
    if key in {f'game-{build.resource}' for build in profiles.BUILDS}:
        paths['index'] = Path(str(image) + '.json')

    def fingerprints():
        return {
            k: dict(path=p.relative_to(root).as_posix(), sha256=sha(p), bytes=p.stat().st_size)
            for k, p in paths.items()
        }

    sources = fingerprints()
    data = image.read_bytes()
    digest = sources['analysis']['sha256']
    if key == 'game-01010004':
        # This historical IDA input carries an .exe extension. Pin the exact bytes.
        if digest != profiles.SEASON1.before_split:
            raise ValueError('expected the original Season 1 analysis EXE for this database')
        kind, index = 'game-1.1', {}
    else:
        kind, index = database.identify(image)
    if kind == 'game':
        expected = 'game-' + profiles.RUNNABLE[index['source_sha256']].resource
    elif kind in ('game-1.1', 'benchmark'):
        build = profiles.SEASON1 if kind == 'game-1.1' else profiles.BENCHMARK
        expected = 'benchmark' if kind == 'benchmark' else 'game-' + build.resource
    elif kind == 'boot':
        version = profiles.BOOT_VIEWS[digest].resource
        expected = 'boot-' + version
    else:
        version = profiles.LAUNCHER_VIEWS[digest].version
        expected = 'launcher-' + version
    if key != expected:
        raise ValueError(f'wrong analysis image for {key}')
    database.step('export', image, output=out / 'ida')

    pe_export.export(data, out / 'analysis')
    if kind == 'game':
        index.pop('source_path', None)
        metadata(out / 'projection.json', index)
    references(out)
    stats = json.loads((out / 'ida/summary.json').read_text(encoding='utf-8'))
    if sources != fingerprints() or stats['input_sha256'] != sources['analysis']['sha256']:
        raise ValueError(f'input changed during export of {key}')
    if kind == 'boot':
        sources['analysis'].update(view='unpacked boot', original_sha256=profiles.BOOT[version])
    elif kind in ('game-1.1', 'benchmark'):
        sources['analysis'].update(view='unpacked ' + kind, original_sha256=build.source)
    elif kind == 'launcher' and version == '1.1':
        sources['analysis'].update(view='unpacked launcher', original_sha256=profiles.LAUNCHER_VIEWS[digest].source)
    metadata(out / 'sources.json', sources)


def references(out):
    """Join exact IDA targets with import slots and PE string starts, keeping shared tails."""

    def records(name):
        opener = zstd().open if name.endswith('.zst') else open
        with opener(out / name, 'rt', encoding='utf-8') as stream:
            next(stream)
            for line in stream:
                yield line.rstrip('\n').split('\t')

    owners = defaultdict(list)
    for entry, start, end, _ in records('ida/chunks.tsv.zst'):
        owners[int(start, 16), int(end, 16)].append(entry)
    chunks = sorted(owners)
    if any(a[1] > b[0] for a, b in zip(chunks, chunks[1:])):
        raise ValueError('distinct IDA chunks overlap, unable to resolve owners')
    starts = [start for start, _ in chunks]

    sites = defaultdict(list)
    for site, target, kind, _, _ in records('ida/xrefs.tsv.zst'):
        if kind == 'data':
            sites[target].append(site)
    with table(out, 'references.tsv', 'functions site target kind value') as write:

        def emit(target, kind, value):
            for site in sites.get(target, ()):
                address = int(site, 16)
                i = bisect_right(starts, address) - 1
                entries = owners[chunks[i]] if i >= 0 and address < chunks[i][1] else []
                write(f'{",".join(entries)}\t{site}\t{target}\t{kind}\t{value}\n')

        for _, dll, _, slot, ordinal, name in records('analysis/imports.tsv'):
            emit(slot, 'import', dll + '!' + (name or '#' + ordinal))
        for _, va, codec, value in records('analysis/strings.tsv.zst'):
            emit(va, codec, value)


def inventory(root):
    for path in sorted(root.rglob('*')):
        if path.is_file() and path != root / 'manifest.jsonl':
            yield path.relative_to(root).as_posix(), path


def rows(path):
    if path.suffix not in ('.zst', '.tsv', '.jsonl'):
        return None
    opener = zstd().open if path.suffix == '.zst' else open
    with opener(path, 'rb') as stream:
        return sum(block.count(b'\n') for block in iter(lambda: stream.read(1 << 20), b'')) - int(
            path.suffix != '.jsonl'
        )


def publish_manifest(root):
    with (root / 'manifest.jsonl').open('x', encoding='utf-8', newline='\n') as stream:
        for name, path in inventory(root):
            record = dict(path=name, bytes=path.stat().st_size, sha256=sha(path), rows=rows(path))
            stream.write(json.dumps(record, sort_keys=True) + '\n')


def verify(root):
    """Only enumerate local files. Never follow a path supplied by a manifest entry."""
    expected = {}
    for line in (root / 'manifest.jsonl').read_text(encoding='utf-8').splitlines():
        record = json.loads(line)
        if (
            not isinstance(record, dict)
            or not isinstance(record.get('path'), str)
            or not {'bytes', 'sha256', 'rows'} <= record.keys()
        ):
            raise ValueError('invalid manifest record')
        name = record['path']
        if name in expected:
            raise ValueError(f'duplicate manifest entry {name}')
        expected[name] = record
    if not expected:
        raise ValueError('empty manifest')
    actual = dict(inventory(root))
    if actual.keys() != expected.keys():
        raise ValueError(f'missing or unexpected files: {sorted(actual.keys() ^ expected.keys())}')
    total = 0
    for name, path in actual.items():
        record = expected[name]
        if path.stat().st_size != record['bytes'] or sha(path) != record['sha256']:
            raise ValueError(f'wrong size or SHA-256 for {name}')
        if rows(path) != record['rows']:
            raise ValueError(f'wrong row count for {name}')
        total += record['bytes']
    print(f'Verified {len(actual)} files, {total:,} bytes')


def publish(stage, target):
    publish_manifest(stage)
    verify(stage)
    target.parent.mkdir(exist_ok=True, parents=True)
    if stage.drive.casefold() == target.drive.casefold():
        stage.rename(target)
        return
    # A rename across volumes is impossible. Keep the final name unpublished until verified.
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        copy = Path(tmp) / 'pe-dumps'
        shutil.copytree(stage, copy)
        verify(copy)
        copy.rename(target)


def export(args):
    root = args.recovery.resolve(strict=True)
    target = args.out.absolute() / f'PC_{args.build}' / 'pe-dumps'
    if target.exists() or target.is_symlink():
        raise ValueError('choose a new output directory')
    tools = {p: version(p) for p in ('pefile', 'iced-x86', 'idapro', 'unpack-pc')}
    tools.update(python=platform.python_version(), zstd=zstd().zstd_version, zstd_level=ZSTD_LEVEL)
    with tempfile.TemporaryDirectory() as tmp:
        stage = Path(tmp) / 'pe-dumps'
        stage.mkdir()
        metadata(stage / 'tools.json', tools)
        with ThreadPoolExecutor(max_workers=3) as pool:
            jobs = [
                pool.submit(export_one, root, stage / folder, key, root / image)
                for folder, (key, image) in SETS[args.build].items()
            ]
            for job in jobs:
                job.result()
        publish(stage, target)
    print(target)
