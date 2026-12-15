"""Windows network isolation and interactive local DDON 2.3 playtests."""

import ctypes
import getpass
import hashlib
import os
import re
import subprocess
import sys
import time
import uuid
import winreg
from contextlib import ExitStack, contextmanager
from datetime import datetime
from pathlib import Path

from . import profiles

_POWERSHELL = Path(os.environ['SystemRoot']) / 'System32/WindowsPowerShell/v1.0/powershell.exe'


def check_server():
    """Read listener state without connecting to either service."""
    script = r"""
$ErrorActionPreference = 'Stop'
if (Get-Process -Name DDO -ErrorAction SilentlyContinue) { 'DDO' }
Get-NetTCPConnection -State Listen | Where-Object LocalAddress -eq '127.0.0.1' |
    Select-Object -ExpandProperty LocalPort
"""
    result = subprocess.run(
        [_POWERSHELL, '-NoProfile', '-NonInteractive', '-Command', script],
        capture_output=True,
        text=True,
        errors='replace',
        check=False,
    )
    if result.returncode:
        raise OSError(result.stderr.strip())
    check_listeners(result.stdout.splitlines())


def check_listeners(state):
    if 'DDO' in state:
        raise ValueError('close the running DDO.exe before starting a monitored test')
    for port in ('52099', '52100'):
        if port not in state:
            raise ValueError(f'start the local server first. No listener on 127.0.0.1:{port}')


# Pass every path as data. A quote in a game folder must never change the PowerShell program.
_RULES = r"""
$ErrorActionPreference = 'Stop'
$program = $env:DDON_PROGRAM
$tag = $env:DDON_TAG
$remote = @('Any')
if ($env:DDON_ACTION -eq 'local') {
    $remote = @('0.0.0.1-126.255.255.255','128.0.0.0-255.255.255.254',
                '::2-feff:ffff:ffff:ffff:ffff:ffff:ffff:ffff')
}
$owned = @()
try {
    foreach ($direction in 'Outbound','Inbound') {
        $name = "$tag $direction"
        $existing = @(Get-NetFirewallRule -DisplayName $name -ErrorAction SilentlyContinue)
        if ($env:DDON_ACTION -eq 'remove') {
            foreach ($rule in $existing) {
                if (($rule | Get-NetFirewallApplicationFilter).Program -eq $program -and
                    $rule.Action -eq 'Block' -and $rule.Direction -eq $direction) {
                    Remove-NetFirewallRule -Name $rule.Name
                }
            }
            continue
        }
        if ($existing.Count) { throw "Rule already exists: $name" }
        $rule = New-NetFirewallRule -Name $name -DisplayName $name -Direction $direction -Program $program -RemoteAddress $remote -Action Block -Profile Any
        $owned += $rule.Name
        $active = Get-NetFirewallRule -Name $rule.Name -PolicyStore ActiveStore
        if ($active.Enabled -ne 'True' -or $active.Action -ne 'Block' -or
            $active.Profile -ne 'Any' -or $active.Direction -ne $direction -or
            ($active | Get-NetFirewallApplicationFilter).Program -ne $program) {
            throw "Firewall rule is not active: $name"
        }
    }
    if ($owned.Count -and (Get-NetFirewallProfile -PolicyStore ActiveStore | Where-Object Enabled -ne 'True')) {
        throw 'A firewall profile is disabled'
    }
} catch {
    foreach ($name in $owned) { Remove-NetFirewallRule -Name $name -ErrorAction Continue }
    throw
}
"""


def firewall(exe, name, action):
    env = dict(os.environ, DDON_PROGRAM=str(exe), DDON_TAG=name, DDON_ACTION=action)
    result = subprocess.run(
        [_POWERSHELL, '-NoProfile', '-NonInteractive', '-Command', _RULES],
        env=env,
        capture_output=True,
        text=True,
        errors='replace',
        check=False,
    )
    if result.returncode:
        raise OSError(f'firewall {action} for {name}: {result.stderr.strip()}')


@contextmanager
def isolate(exe, *, local=False):
    name = 'DDON session ' + uuid.uuid4().hex
    print(f'Firewall rules: {name} Inbound / Outbound', flush=True)
    firewall(exe, name, 'local' if local else 'add')
    try:
        yield
    finally:
        firewall(exe, name, 'remove')


def check_resources(folder, build):
    if not (folder / 'nativePC').is_dir():
        raise ValueError(f'missing nativePC in {folder}')
    if build == profiles.BENCHMARK:
        for number in range(1, 6):
            scene = folder / 'nativePC/Benchmark' / f'Scene{number:02}/snd/wave'
            for suffix in ('.sngw', '_sfx.sngw'):
                asset = scene / f's{number:02}{suffix}'
                if not asset.is_file():
                    raise ValueError(f'missing benchmark asset {asset}')
        return
    version = (folder / 'dlinfo/versionlist').read_text(encoding='ascii').strip()
    if version != build.resource:
        raise ValueError(f'client {build.resource} requires matching resources, found {version!r}')


def launch_line(build, token):
    if not re.fullmatch('[a-zA-Z0-9]{1,20}', token):
        raise ValueError('use a local account token of 1 to 20 letters or digits')
    return (
        f'addr=127.0.0.1 port=52100 token={token} DL=http://127.0.0.1:52099/win/ LVer={profiles.LVER} RVer={build.rver}'
    )


@contextmanager
def minidumps(folder, view, name):
    """Own only the new per-executable key, leaving existing WER policies intact."""
    key = r'SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps' + '\\' + name
    try:
        existing = winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, key, 0, winreg.KEY_READ | view)
    except FileNotFoundError:
        pass
    else:
        existing.Close()
        raise ValueError(f'{name} already has crash dump settings. Existing settings left intact')
    with winreg.CreateKeyEx(winreg.HKEY_LOCAL_MACHINE, key, 0, winreg.KEY_WRITE | view) as settings:
        try:
            winreg.SetValueEx(settings, 'DumpFolder', 0, winreg.REG_EXPAND_SZ, str(folder))
            winreg.SetValueEx(settings, 'DumpType', 0, winreg.REG_DWORD, 1)
            winreg.SetValueEx(settings, 'DumpCount', 0, winreg.REG_DWORD, 3)
            yield
        finally:
            winreg.DeleteKeyEx(winreg.HKEY_LOCAL_MACHINE, key, view)


@contextmanager
def crash_dumps(folder, name='DDO.exe'):
    if name.lower() not in ('ddo.exe', 'ddo_launcher.exe', profiles.BENCHMARK.filename.lower()):
        raise ValueError('--crash-dumps requires a game, launcher or benchmark executable')
    folder.mkdir()
    with ExitStack() as stack:
        for view in (winreg.KEY_WOW64_64KEY, winreg.KEY_WOW64_32KEY):
            stack.enter_context(minidumps(folder, view, name))
        yield


def monitor(client, log, window, *, now=datetime.now):
    """Let the player exit normally, including if monitoring is interrupted."""

    def record(message):
        print(now().astimezone().isoformat(), message, file=log, flush=True)

    record(f'Started DDO.exe pid={client.pid}')
    try:
        while client.poll() is None:
            try:
                client.wait(timeout=3)
            except subprocess.TimeoutExpired:
                hwnd = window(client.pid)
                status = 'unknown' if not hwnd else str(not ctypes.windll.user32.IsHungAppWindow(hwnd))
                record(f'pid={client.pid} responding={status}')
    finally:
        while client.poll() is None:
            try:
                print('Close the game to finish monitoring and remove the temporary rules.', flush=True)
                client.wait()
            except KeyboardInterrupt:
                continue
        record(f'Exit 0x{client.returncode:08X}')
    return client.returncode


def play(args):
    exe = Path(args.exe).resolve(strict=True)
    build = profiles.RUNNABLE.get(hashlib.sha256(exe.read_bytes()).hexdigest())
    if build == profiles.BENCHMARK:
        raise ValueError('use tools run for the standalone benchmark')
    if build == profiles.SEASON1:
        raise ValueError('Season 1 supports offline startup with tools run. Local play requires Season 2.')
    if not build or exe.name.lower() != 'ddo.exe':
        raise ValueError('play requires a verified March or May rebuild staged as DDO.exe')
    check_resources(exe.parent, build)
    print(f'Client {build.resource}, LVer={profiles.LVER} RVer={build.rver}')
    print(f'Server download: launcher_version = "{profiles.LAUNCHER_VERSION}", game_version = "{build.game_version}"')
    if args.check:
        return
    if not ctypes.windll.shell32.IsUserAnAdmin() or not sys.stdin.isatty():
        raise ValueError('use play in an interactive administrator console')
    check_server()
    line = launch_line(build, getpass.getpass('Local test account token: '))
    session = Path(args.session).resolve()
    session.mkdir()
    dumps = session / 'dumps'
    with (session / 'monitor.log').open('x', encoding='utf-8') as log, isolate(exe, local=True), crash_dumps(dumps):
        print(f'Monitoring until game exit. Output: {session}', flush=True)
        client = subprocess.Popen([str(exe), line], cwd=exe.parent)
        code = monitor(client, log, args.window)
        # Allow Windows Error Reporting to complete after process exit.
        time.sleep(6)
        count = len(list(dumps.glob('*.dmp')))
        print(f'Dump count {count}', file=log)
        print(f'Exit 0x{code:08X}, {count} minidumps')
    if code or count:
        raise SystemExit(1)
