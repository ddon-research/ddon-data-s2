"""Build a new IDA database, or review a closed database through private copies."""

import hashlib
import json
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from . import capture, functions, profiles


def step(action, image, **options):
    # IDA has process-global state. Each stage gets a fresh idalib runtime.
    print(f'IDA {action} / {image.name}', flush=True)
    job = json.dumps(dict(action=action, image=image, **options), default=str)
    subprocess.run(
        [sys.executable, '-X', 'utf8', '-I', '-m', 'unpack_pc.ida_base'], input=job.encode('ascii'), check=True
    )


def identify(image):
    if image.suffix.lower() != '.pe':
        raise ValueError('use the .pe from analyze')
    digest = hashlib.sha256(image.read_bytes()).hexdigest()
    if digest in profiles.LAUNCHER_VIEWS:
        return 'launcher', {}
    if digest in profiles.BOOT_VIEWS:
        return 'boot', {}
    if digest == profiles.SEASON1.before_split:
        return 'game-1.1', {}
    if digest == profiles.BENCHMARK.before_split:
        return 'benchmark', {}
    if digest not in functions.VIEW_SHA256.values():
        raise ValueError('unknown analysis image, use analyze on a verified executable')
    index = json.loads(Path(str(image) + '.json').read_text(encoding='utf-8'))
    build = profiles.RUNNABLE.get(index.get('source_sha256'))
    if (
        not build
        or functions.VIEW_SHA256[build.resource] != digest
        or index.get('sha256') != digest
        or not index.get('functions')
        or not index.get('winmain')
    ):
        raise ValueError('expected matching game PE and index from analyze')
    return 'game', index


def game_source(image, index, explicit):
    candidates = (
        [explicit]
        if explicit
        else [
            Path(index.get('source_path') or image.with_suffix('.exe')),
            image.parent.parent / 'playtest/DDO.exe',
        ]
    )
    for candidate in candidates:
        if candidate.is_file() and hashlib.sha256(candidate.read_bytes()).hexdigest() == index['source_sha256']:
            return candidate.resolve()
    raise ValueError('supply the matching verified runnable with --exe DDO.exe')


def screen(image, kind, output, *, exhaustive=False, compare=None, unowned=False):
    if kind == 'launcher':
        if compare and identify(compare)[0] != 'launcher':
            raise ValueError('compare requires another launcher view')
        step('launcher', image, output=output, exhaustive=exhaustive, compare=compare, unowned=unowned)
    elif kind != 'game' or compare or unowned:
        raise ValueError('review supports projected 2.3 games and launchers, --compare and --unowned only launchers')
    else:
        step('audit' if exhaustive else 'review', image, output=output)


def review(args):
    image = args.image.resolve(strict=True)
    kind, _ = identify(image)
    capture.require_new(args.out)
    screen(image, kind, args.out, exhaustive=args.all, compare=args.compare, unowned=args.unowned)


def create(args):
    permanent = args.image.resolve(strict=True)
    kind, index = identify(permanent)
    if kind != 'game' and args.exe:
        raise ValueError('--exe applies to the game only')
    reviewable = kind in ('game', 'launcher')
    if not reviewable and args.all:
        raise ValueError('--all requires a projected 2.3 game or a launcher')
    source = game_source(permanent, index, args.exe) if kind == 'game' else None
    directory = (args.out or permanent.parent).resolve(strict=True)
    base = directory / permanent.name
    suffixes = ['.i64', '.report.json']
    if reviewable:
        suffixes.append('.review.csv')
        if args.all:
            suffixes.append('.audit.csv')
    capture.require_new(*(str(base) + s for s in suffixes + ['.id0', '.id1', '.id2', '.til', '.nam']))
    if directory != permanent.parent and base.exists() and not base.samefile(permanent):
        raise ValueError('another input with this name exists in the output directory')
    with tempfile.TemporaryDirectory(prefix='ddon-ida-', dir=directory) as tmp:
        image = Path(tmp) / permanent.name
        shutil.copyfile(permanent, image)
        if source:
            shutil.copyfile(str(permanent) + '.json', str(image) + '.json')
        step('create', image, kind=kind, permanent=permanent, source=source)
        step('verify', image, kind=kind, permanent=permanent)
        if reviewable:
            screen(image, kind, Path(str(image) + '.review.csv'))
            if args.all:
                screen(image, kind, Path(str(image) + '.audit.csv'), exhaustive=True)
        # Windows rename is exclusive. Publish only after every check finishes.
        published = []
        try:
            for suffix in suffixes:
                target = Path(str(base) + suffix)
                Path(str(image) + suffix).rename(target)
                published.append(target)
        except OSError:
            for target in published:
                target.unlink()
            raise
        for path in published:
            print(path)
