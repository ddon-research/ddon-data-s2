"""Recover the DDON benchmark and verified 1.1 and 2.3 Windows installations."""

import argparse
import math
import struct
import subprocess
import sys
from contextlib import ExitStack, redirect_stderr, redirect_stdout
from pathlib import Path

from . import capture, database, launcher, pipeline, session, static, urls


def parser():
    root = argparse.ArgumentParser(prog='unpack-pc', description=__doc__)
    root.add_argument('--log', help=argparse.SUPPRESS)
    commands = root.add_subparsers(dest='command', required=True)

    def add(group, name, fn, description, *positional, elevate=False):
        command = group.add_parser(name, help=description, description=description)
        for arg in positional:
            command.add_argument(arg, type=Path)
        if elevate:
            command.add_argument('--elevate', action='store_true', help='request Windows administrator rights')
        command.set_defaults(fn=fn)
        return command

    p = add(
        commands,
        'dump',
        pipeline.dump,
        'Rebuild a benchmark, game or launcher EXE, or unpack a boot helper directly to an analysis PE.',
        'source',
        elevate=True,
    )
    p.add_argument('--out', required=True, type=Path, metavar='NEW.exe|ddo_boot.pe')
    p.add_argument('--timeout', type=float, default=60, help='seconds per live capture (default 60)')
    p.add_argument('--runs', type=int, default=3, help='live samples to compare (default 3)')
    mode = p.add_mutually_exclusive_group()
    mode.add_argument('--from-capture', action='store_true', help='read a saved BIN and its .json instead of launching')
    mode.add_argument('--keep-image', type=Path, metavar='NEW.bin', help='retain the raw capture and its .json')
    p = add(commands, 'analyze', pipeline.analyze, 'Produce a static IDA view from a verified runnable.', 'source')
    p.add_argument('--out', required=True, type=Path, metavar='NEW.pe')
    p = add(
        commands, 'ida', database.create, 'Run IDA, recover supported functions and verify a new database.', 'image'
    )
    p.add_argument('--out', type=Path, metavar='DIR', help='existing output folder (default beside PE)')
    p.add_argument('--exe', type=Path, help='matching game executable if the index source moved')
    p.add_argument('--all', action='store_true', help='also decompile every saved game or launcher function')

    group = commands.add_parser('tools', help='Optional diagnostics, playtests and launcher settings.')
    tools = group.add_subparsers(dest='tool', required=True)
    p = add(tools, 'export', static.export, 'Export one set of offline PE and IDA tables.', 'recovery')
    p.add_argument(
        '--build',
        required=True,
        choices=static.SETS,
        help='Use the IDA9.5 root for 01010004 and Benchmark, the 2.3 recovery folder otherwise.',
    )
    p.add_argument('--out', required=True, type=Path, metavar='BINARIES', help='Create PC_<build>/pe-dumps here.')
    add(tools, 'verify', lambda args: static.verify(args.folder), 'Check the static dump manifest.', 'folder')
    add(tools, 'inspect', capture.inspect, 'Identify a PE and display entry and version details.', 'exe')
    p = add(tools, 'review', database.review, 'Review a closed database through a disposable copy.', 'image')
    p.add_argument('--out', required=True, type=Path, metavar='NEW.csv')
    mode = p.add_mutually_exclusive_group()
    mode.add_argument('--all', action='store_true', help='decompile every saved function')
    mode.add_argument('--unowned', action='store_true', help='launcher calls outside known functions')
    mode.add_argument('--compare', type=Path, help='compare against the other launcher PE and database')
    p = add(
        tools,
        'launcher',
        launcher.stage,
        'Stage a standalone launcher or a complete local playtest.',
        'image',
        'game',
        'target',
    )
    p.add_argument('--local', type=Path, metavar='DDO.exe', help='include this verified game, boot and local URL')
    p = add(tools, 'patch-url', urls.write, 'Change the startup origin in a new runnable launcher copy.', 'source')
    p.add_argument('--out', dest='output', type=Path, required=True, metavar='NEW.exe')
    p.add_argument('--url', default=urls.LOCAL.decode(), help='origin (default %(default)s)')
    p = add(
        tools,
        'stage',
        lambda args: capture.stage(args.game_dir, args.work_dir, args.exe),
        'Prepare a game folder with linked resources.',
        'game_dir',
        'work_dir',
    )
    p.add_argument('--exe', type=Path, required=True, help='game executable to copy into the new folder')
    add(
        tools,
        'detach',
        lambda args: capture.detach(args.work_dir),
        'Remove only the recorded resource junctions.',
        'work_dir',
    )
    p = add(tools, 'play', session.play, 'Check or monitor a local game session.', 'exe')
    p.set_defaults(window=capture.main_window)
    mode = p.add_mutually_exclusive_group(required=True)
    mode.add_argument('--session', help='new directory for the process log and crash dumps, elevated console only')
    mode.add_argument(
        '--check', action='store_true', help='verify build and data, show local settings without launching'
    )
    p = add(tools, 'run', capture.run, 'Run a staged executable offline for a limited time.', 'exe', elevate=True)
    p.add_argument('--seconds', type=float, default=30)
    p.add_argument('--crash-dumps', type=Path, metavar='NEW_DIR', help='save offline crash minidumps')
    p.add_argument(
        '--windowed', action='store_true', help="run with the game's config set to a 1280x720 window, then restore it"
    )
    p.add_argument(
        '--screenshot', default='screenshot', help='path prefix (or a %%d pattern) for --screenshot-at BMP captures'
    )
    p.add_argument(
        '--screenshot-at', type=float, nargs='*', default=[], help='elapsed seconds at which to capture the window'
    )
    return root


def main(argv=None):
    ap = parser()
    args = ap.parse_args(argv)
    for name in ('seconds', 'timeout', 'runs'):
        value = getattr(args, name, 1)
        if not math.isfinite(value) or value <= 0:
            ap.error('invalid --' + name.replace('_', '-'))
    with ExitStack() as stack:
        if args.log:
            log = stack.enter_context(open(args.log, 'x', encoding='utf-8', buffering=1))
            stack.enter_context(redirect_stdout(log))
            stack.enter_context(redirect_stderr(log))
        dispatch(args)


def dispatch(args):
    try:
        args.fn(args)
    except (ValueError, OSError, RuntimeError, struct.error, subprocess.CalledProcessError) as e:
        print(f'{args.command}: {e}', file=sys.stderr)
        sys.exit(1)
    except SystemExit as e:
        if e.code not in (None, 0):
            print(e.code if isinstance(e.code, str) else f'exit {e.code}')
            sys.exit(1 if isinstance(e.code, str) else e.code)
