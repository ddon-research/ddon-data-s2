"""Convert between launcher views and stage a playtest."""

import hashlib
import shutil

from . import capture
from .capture import Pe
from .profiles import BENCHMARK, BOOT, LAUNCHER_VIEWS, LAUNCHERS, RUNNABLE, SEASON1, join_tail, writable_tail
from .urls import LOCAL, STARTUP, patch

LOCAL_HASHES = {item.rebuilt: item.local for item in LAUNCHERS}


def local_copy(output):
    digest = LOCAL_HASHES.get(hashlib.sha256(output).hexdigest())
    if not digest:
        raise ValueError('expected a verified launcher')
    local = patch(output, LOCAL.decode())
    if hashlib.sha256(local).hexdigest() != digest:
        raise ValueError('unexpected local launcher hash')
    return local


def prepare(data):
    profile = LAUNCHER_VIEWS.get(hashlib.sha256(data).hexdigest())
    if not profile:
        raise ValueError('expected a verified launcher analysis PE')
    output = writable_tail(data, Pe(data), profile.tail_pages)
    if output[1024:] != data[1024:] or hashlib.sha256(output).hexdigest() != profile.rebuilt:
        raise ValueError('unexpected changes outside the measured launcher headers')
    return output


def analysis_view(data):
    """Undo only the measured runtime header split and optional startup edit."""
    if hashlib.sha256(data).hexdigest() in LAUNCHER_VIEWS:
        return data
    normalized = patch(data, STARTUP.decode())
    view = join_tail(normalized, Pe(normalized))
    if prepare(view) != normalized:
        raise ValueError('launcher header round trip failed')
    return view


def copy_assets(root, target):
    system = root / 'nativePC/system'
    for file in (system / 'texture/sysfont_AM_NOMIP.tex', root / 'config.ini', root / 'dlinfo/versionlist'):
        if not file.is_file():
            raise ValueError(f'missing asset {file}')
    target.mkdir(parents=True)
    (target / 'temp').mkdir()
    (target / 'dlinfo').mkdir()
    shutil.copyfile(root / 'config.ini', target / 'config.ini')
    shutil.copyfile(root / 'dlinfo/versionlist', target / 'dlinfo/versionlist')
    shutil.copytree(system, target / 'nativePC/system')


def stage(args):
    output = prepare(analysis_view(args.image.read_bytes()))
    root = args.game.resolve(strict=True)
    target = args.target.resolve()
    if target.is_relative_to(root) or target.exists():
        raise ValueError('choose a new destination outside the game directory')
    if args.local:
        build = RUNNABLE.get(hashlib.sha256(args.local.read_bytes()).hexdigest())
        if not build or build == BENCHMARK:
            raise ValueError('expected a verified rebuilt DDO.exe')
        digest = hashlib.sha256(output).hexdigest()
        profile = next(p for p in LAUNCHERS if p.rebuilt == digest)
        if (profile.version == '1.1') != (build == SEASON1):
            raise ValueError('launcher and game must be from the same season')
        output = local_copy(output)
        boot = (root / 'ddo_boot.exe').read_bytes()
        if hashlib.sha256(boot).hexdigest() != BOOT[build.resource]:
            raise ValueError('expected the matching ddo_boot.exe for return to launcher')
        capture.stage(root, target, args.local, private={'system'})
        with (target / 'ddo_boot.exe').open('xb') as f:
            f.write(boot)
    else:
        copy_assets(root, target)
    exe = target / 'ddo_launcher.exe'
    with exe.open('xb') as f:
        f.write(output)
    print(exe, hashlib.sha256(output).hexdigest())
