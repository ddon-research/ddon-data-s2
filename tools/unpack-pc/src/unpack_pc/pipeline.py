"""Public file transformations for verified PC originals and derivatives."""

import hashlib
import json
import shutil
import tempfile
from pathlib import Path

from . import capture, launcher, profiles, projection, session


def write(path, data):
    with path.open('xb') as stream:
        stream.write(data)
    print(path, hashlib.sha256(data).hexdigest())


def rebuild(data, meta):
    build, slots, twins, result = capture.rebuild(data, meta)
    if not build:
        if hashlib.sha256(result).hexdigest() != profiles.PACKED_LAUNCHERS[meta['source_sha256']].view:
            raise ValueError('launcher capture differs from the verified view, check capture timing and runs')
        result = launcher.prepare(result)
    print(f'Verified {build or "launcher"}, {slots} imports, {twins} additional arrays')
    return result


def live(args, digest):
    exe = args.source.resolve(strict=True)
    if exe.suffix.lower() != '.exe':
        raise ValueError('live capture requires an original .exe')
    if digest in profiles.PACKED:
        session.check_resources(exe.parent, profiles.PACKED[digest])
    capture.need_admin(args)
    with tempfile.TemporaryDirectory(prefix='ddon-capture-') as tmp:
        work = Path(tmp) / 'client'
        try:
            if digest in profiles.PACKED:
                capture.stage(exe.parent, work, exe)
                client = work / profiles.PACKED[digest].filename
            elif digest in profiles.PACKED_BOOT:
                work.mkdir()
                client = work / 'ddo_boot.exe'
                shutil.copyfile(exe, client)
            else:
                launcher.copy_assets(exe.parent, work)
                client = work / 'ddo_launcher.exe'
                shutil.copyfile(exe, client)
            data, meta = capture.capture_image(client, digest, args.runs, args.timeout)
        finally:
            if (work / capture.STAGE_RECORD).is_file():
                capture.detach(work)
    if args.keep_image:
        write(args.keep_image, data)
        with Path(str(args.keep_image) + '.json').open('x', encoding='utf-8') as stream:
            json.dump(meta, stream, indent=1, sort_keys=True)
    return rebuild(data, meta)


def dump(args):
    capture.require_new(args.out, args.keep_image, args.keep_image and str(args.keep_image) + '.json')
    if args.from_capture:
        meta = json.loads(Path(str(args.source) + '.json').read_text(encoding='utf-8'))
        digest = meta.get('source_sha256') if isinstance(meta, dict) else None
        if not isinstance(digest, str):
            raise ValueError('invalid capture sidecar')
    else:
        data = args.source.read_bytes()
        digest = hashlib.sha256(data).hexdigest()
    boot = digest in profiles.PACKED_BOOT
    if args.out.suffix.lower() != ('.pe' if boot else '.exe'):
        raise ValueError('boot produces an analysis-only .pe' if boot else 'dump writes a runnable .exe')
    if args.from_capture:
        result = rebuild(args.source.read_bytes(), meta)
    elif digest in profiles.PACKED or digest in profiles.PACKED_LAUNCHERS or boot:
        result = live(args, digest)
    elif args.keep_image:
        raise ValueError('--keep-image requires a packed original')
    elif digest in profiles.LAUNCHER_VIEWS:
        result = launcher.prepare(data)
    else:
        raise ValueError('expected a supported original benchmark, game, launcher, boot helper or retained launcher PE')
    write(args.out, result)


def analyze(args):
    source, output = args.source, args.out
    if output.suffix.lower() != '.pe':
        raise ValueError('analyze writes an analysis-only .pe')
    capture.require_new(output, str(output) + '.json', str(output) + '.i64', str(output) + '.id0')
    data = source.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    build = profiles.RUNNABLE.get(digest)
    if build in (profiles.SEASON1, profiles.BENCHMARK):
        view = profiles.join_tail(data, capture.Pe(data))
        if build == profiles.SEASON1:
            view = view.replace(b'savedata.s01\0', b'savedata.dat\0', 1)
        if hashlib.sha256(view).hexdigest() != build.before_split:
            raise ValueError(f'{build.resource} analysis image differs from the original capture')
        write(output, view)
    elif build:
        projection.analyze(source, output, data, build)
        print(output, 'and index', str(output) + '.json')
    elif digest in profiles.PACKED_BOOT or digest in profiles.BOOT_VIEWS:
        raise ValueError('boot needs only dump --out ddo_boot.pe followed by ida on the unpacked PE')
    elif digest in profiles.PACKED_LAUNCHERS or digest in profiles.PACKED:
        raise ValueError('packed original, run dump first')
    else:
        write(output, launcher.analysis_view(data))
