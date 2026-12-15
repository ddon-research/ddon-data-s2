"""Exercise DDON capture checks and staging without a client, administrator rights or network access."""

import hashlib
import struct
import subprocess
import sys
from datetime import datetime
from io import StringIO
from types import SimpleNamespace

import pytest

if sys.platform != 'win32':
    pytest.skip('the PC client tools use Win32', allow_module_level=True)

from unpack_pc import audit, capture, profiles, projection, ranges, session, urls
from unpack_pc.cli import main


@pytest.mark.parametrize('command, suffix', [('dump', '.exe'), ('analyze', '.pe')])
def test_original_boot_cannot_be_copied_as_an_unpacked_result(tmp_path, monkeypatch, command, suffix):
    original = tmp_path / 'ddo_boot.exe'
    original.write_bytes(b'boot fixture')
    monkeypatch.setitem(
        profiles.PACKED_BOOT, hashlib.sha256(original.read_bytes()).hexdigest(), profiles.BOOT_BUILDS[0]
    )
    output = tmp_path / ('verified' + suffix)
    with pytest.raises(SystemExit) as exc:
        main([command, str(original), '--out', str(output)])
    assert exc.value.code == 1
    assert original.read_bytes() == b'boot fixture'
    assert set(tmp_path.iterdir()) == {original}


@pytest.mark.parametrize('case', ['wrong-entry', 'truncated', 'mismatched-pair', 'other-changes'])
def test_reject_inconsistent_boot_capture(case):
    digest, build = next(iter(profiles.PACKED_BOOT.items()))
    image = bytearray(build.pair_rva + 8)
    if case == 'truncated':
        image.pop()
    elif case != 'mismatched-pair':
        struct.pack_into('<II', image, build.pair_rva, 0x12345678, 0xEDCBA987)
    meta = dict(
        source_sha256=digest,
        image_sha256=hashlib.sha256(image).hexdigest(),
        entry_rva=build.entry_rva - int(case == 'wrong-entry'),
        size_of_image=len(image),
        unreadable_pages=0,
        volatile=[[0, 1]] if case == 'other-changes' else [],
    )
    with pytest.raises(ValueError, match='boot'):
        capture.rebuild(image, meta)


@pytest.mark.parametrize(
    'command, suffix, options',
    [
        ('dump', '.exe', []),
        ('dump', '.exe', ['--from-capture']),
        ('analyze', '.pe', []),
        ('ida', '.pe', []),
        ('tools review', '.csv', []),
        ('tools patch-url', '.exe', []),
    ],
)
def test_unknown_input_keeps_directory_unchanged(tmp_path, command, suffix, options):
    source = tmp_path / 'unknown.pe'
    source.write_bytes(b'unrecognized')
    with pytest.raises(SystemExit) as exc:
        main([*command.split(), str(source), '--out', str(tmp_path / ('out' + suffix)), *options])
    assert exc.value.code == 1
    assert list(tmp_path.iterdir()) == [source]
    assert source.read_bytes() == b'unrecognized'


@pytest.mark.parametrize(
    'command, suffix',
    [
        ('dump', '.exe'),
        ('analyze', '.pe'),
        ('analyze', '.pe.json'),
        ('analyze', '.pe.i64'),
        ('ida', '.pe.i64'),
        ('ida', '.pe.report.json'),
    ],
)
def test_never_overwrite_an_existing_result(tmp_path, monkeypatch, command, suffix):
    original = tmp_path / 'input.pe'
    original.write_bytes(b'known fixture')
    monkeypatch.setitem(profiles.BOOT, 'fixture', hashlib.sha256(original.read_bytes()).hexdigest())
    existing = tmp_path / ('result' + suffix)
    existing.write_bytes(b'user work')
    if command == 'ida':
        original = original.rename(tmp_path / 'result.pe')
        output = tmp_path
    else:
        output = tmp_path / ('result.exe' if command == 'dump' else 'result.pe')
    with pytest.raises(SystemExit) as exc:
        main([command, str(original), '--out', str(output)])
    assert exc.value.code == 1
    assert set(tmp_path.iterdir()) == {existing, original}
    assert existing.read_bytes() == b'user work'


@pytest.mark.parametrize(
    ('raw', 'expected'),
    [
        ('c3 cc cc', [1]),
        ('8b 41 08 c3', [3, 1]),
        ('74 01 90 c2 04 00', [2, 1, 3]),
        ('e8 fb 0f 00 00 c3', [5, 1]),
        ('e9 fb 0f 00 00', [5]),
        ('75 01 c3 eb fb', [2, 1, 2]),
        ('eb fe', None),  # no terminal
        ('eb 01 cc c3', None),  # gap before the last instruction
        ('74 01 8b c3 c3', None),  # branch into the MOV
        ('75 10 c3', None),  # unresolved conditional exit
        ('ff e0', None),  # indirect destination
        ('e8 10 00 00 00 c3', None),  # unrecognized direct callee
        ('c2 01 00', None),  # unaligned stack cleanup
        ('0f', None),  # truncated
        ('90', None),  # fallthrough
        ('', None),
    ],
)
def test_reachable_range(raw, expected):
    pytest.importorskip('iced_x86')
    assert ranges.decode(bytes.fromhex(raw), 0x401000, {0x402000}, {}) == expected


@pytest.mark.parametrize(
    'middle, valid',
    [
        ([(32, 'no-jumpout', '', '')], True),
        ([(32, 'unavailable', '', 'failure')], True),
        ([(32, 'jumpout', '0x100', '')], True),
        ([(32, 'unknown', '', '')], False),
        ([(16, 'no-jumpout', '', '')], False),
        ([], False),
        ([(32, 'no-jumpout', '', '')] * 2, False),
    ],
)
def test_audit_coverage(tmp_path, middle, valid):
    output = tmp_path / 'audit.csv'
    starts = [16, 32, 48]
    rows = [(16, 'no-jumpout', '', ''), *middle, (48, 'no-jumpout', '', '')]
    if valid:
        audit.write_report(output, starts, iter(rows))
        assert output.read_text().splitlines()[1:] == [
            ','.join([hex(address), status, targets, error]) for address, status, targets, error in rows
        ]
    else:
        with pytest.raises(ValueError):
            audit.write_report(output, starts, iter(rows))
        assert not list(tmp_path.iterdir())


@pytest.mark.parametrize(
    ('url', 'expected'),
    [
        ('http://127.0.0.1:52099/', b'http://127.0.0.1:52099'),
        ('https://startup-server.dd-on.jp', urls.STARTUP),
        ('http://localhost:65535', b'http://localhost:65535'),
        ('http://a:1', b'http://a:1'),
        ('https://startup-server.dd-on.jpx', None),
        ('https://test:0', None),
        ('https://test:65536', None),
        ('https://example.test/a', None),
        ('http://test?x', None),
        ('http://user@test', None),
        ('http://host#tag', None),
        ('http://a..b', None),
        ('http://999.0.0.1', None),
        ('http://a\n', None),
        ('http://é', None),
        ('file://test', None),
        ('', None),
    ],
)
def test_launcher_target(monkeypatch, url, expected):
    source = b'MZ' + urls.STARTUP + b'\0/startup/entry'
    monkeypatch.setattr(urls, 'RUNNABLES', {len(source): (2, hashlib.sha256(source).hexdigest())})
    if expected is None:
        with pytest.raises(ValueError):
            urls.patch(source, url)
        return
    result = urls.patch(source, url)
    assert result == b'MZ' + expected.ljust(31, b'\0') + b'\0/startup/entry'
    assert urls.patch(result, urls.STARTUP.decode()) == source


@pytest.mark.parametrize('change', ['truncated', 'header', 'path'])
def test_launcher_rejects_changed_image(monkeypatch, change):
    source = b'MZ' + urls.STARTUP + b'\0/path'
    monkeypatch.setattr(urls, 'RUNNABLES', {len(source): (2, hashlib.sha256(source).hexdigest())})
    changed = {'truncated': source[:-1], 'header': b'X' + source[1:], 'path': source[:-1] + b'x'}
    with pytest.raises(ValueError):
        urls.patch(changed[change], 'http://localhost')


@pytest.mark.parametrize(
    ('pages', 'cut', 'expected'),
    [
        pytest.param(1, 0x3000, True, id='launcher-22'),
        pytest.param(2, 0x2000, True, id='launcher-23-or-may'),
        pytest.param(0, 0x4000, False, id='empty'),
        pytest.param(2, 0x3000, False, id='page-count-mismatch'),
        pytest.param(1, 0x3001, False, id='unaligned'),
        pytest.param(3, 0x1000, False, id='would-make-crt-writable'),
    ],
)
def test_runtime_data_pages(pages, cut, expected):
    pe = SimpleNamespace(sec_table=512, nt=128, nsec=2, opt=152, sections=[('.rdata', 4096, 12288, 4096, 12288, 512)])
    data = bytearray(16384)
    struct.pack_into('<I', data, pe.opt + 60, 1024)
    struct.pack_into('<8sIIIIIIHHI', data, 512, b'.rdata', 12288, 4096, 12288, 4096, 0, 0, 0, 0, 0x40000040)
    data[552:557] = b'.data'
    data[4096:] = bytes(range(256)) * 48
    if not expected:
        with pytest.raises(ValueError, match='layout'):
            profiles.split_tail(data, pe, cut=cut, pages=pages)
        return
    out = profiles.split_tail(data, pe, cut=cut, pages=pages)
    assert struct.unpack_from('<H', out, pe.nt + 6) == (3,)
    assert struct.unpack_from('<IIII', out, 520) == (cut - 4096, 4096, cut - 4096, 4096)
    assert struct.unpack_from('<I', out, 548) == (0x40000040,)
    assert struct.unpack_from('<IIII', out, 560) == (pages * 4096, cut, pages * 4096, cut)
    assert struct.unpack_from('<I', out, 588) == (0xC0000040,)
    assert out[592:632] == data[552:592]
    assert out[1024:] == data[1024:]


@pytest.mark.parametrize('profile', ['SEASON1', 'BENCHMARK'])
def test_analysis_round_trip(tmp_path, monkeypatch, profile):
    """A four-page .rdata keeps a read-only prefix and three startup pages."""
    data = bytearray(0x5000)
    data[:2] = b'MZ'
    struct.pack_into('<I', data, 0x3C, 128)
    struct.pack_into('<4sHH', data, 128, b'PE\0\0', 0x14C, 1)
    struct.pack_into('<H', data, 148, 224)
    struct.pack_into('<H', data, 152, 0x10B)
    struct.pack_into('<II', data, 152 + 56, len(data), 1024)
    struct.pack_into('<8sIIIIIIHHI', data, 376, b'.rdata', 16384, 4096, 16384, 4096, 0, 0, 0, 0, 0x40000040)
    data[4096:4109] = b'savedata.dat\0'
    original = bytes(data)
    if profile == 'SEASON1':
        data[4096:4109] = b'savedata.s01\0'
    runtime = profiles.split_tail(data, capture.Pe(data), cut=8192, pages=3)
    real = getattr(profiles, profile)
    build = profiles.Build(
        real.resource, None, 0, 0, 'fixture', hashlib.sha256(runtime).hexdigest(), hashlib.sha256(original).hexdigest()
    )
    monkeypatch.setattr(profiles, profile, build)
    monkeypatch.setitem(profiles.RUNNABLE, build.rebuilt, build)
    assert profiles.finish(original, capture.Pe(original), build) == runtime
    exe, view = tmp_path / 'DDO.exe', tmp_path / 'DDO.pe'
    exe.write_bytes(runtime)
    main(['analyze', str(exe), '--out', str(view)])
    assert view.read_bytes() == original
    assert exe.read_bytes() == runtime


@pytest.mark.parametrize('name', ['other.exe', 'ddo_boot.exe', 'subdir\\DDO.exe'])
def test_crash_settings_reject_unknown_programs(tmp_path, name):
    folder = tmp_path / 'dumps'
    with pytest.raises(ValueError, match='crash-dumps'), session.crash_dumps(folder, name):
        pytest.fail('unexpected crash reporting scope')
    assert not folder.exists()


@pytest.mark.parametrize('missing', [None, 's01.sngw', 's05_sfx.sngw'])
def test_benchmark_staging(tmp_path, monkeypatch, missing):
    game, stage = tmp_path / 'installed', tmp_path / 'test'
    for i in range(1, 6):
        wave = game / f'nativePC/Benchmark/Scene{i:02}/snd/wave'
        wave.mkdir(parents=True)
        for name in (f's{i:02}.sngw', f's{i:02}_sfx.sngw'):
            if name != missing:
                (wave / name).touch()
    exe = tmp_path / 'rebuilt.exe'
    exe.write_bytes(b'benchmark fixture')
    monkeypatch.setitem(profiles.RUNNABLE, hashlib.sha256(exe.read_bytes()).hexdigest(), profiles.BENCHMARK)
    command = ['tools', 'stage', str(game), str(stage), '--exe', str(exe)]
    if missing:
        with pytest.raises(SystemExit) as exc:
            main(command)
        assert exc.value.code == 1
        assert not stage.exists()
        return
    main(command)
    try:
        assert (stage / 'Dragon’s Dogma Online Benchmark.exe').read_bytes() == exe.read_bytes()
        assert not (stage / 'DDO.exe').exists()
        assert (stage / 'nativePC/Benchmark').samefile(game / 'nativePC/Benchmark')
    finally:
        main(['tools', 'detach', str(stage)])


@pytest.mark.parametrize(
    'name,product',
    [('DDO.exe', "Dragon's Dogma Online"), ('Dragon’s Dogma Online Benchmark.exe', "Dragon's Dogma Online Benchmark")],
)
def test_display_config_isolation(tmp_path, monkeypatch, name, product):
    monkeypatch.setenv('LOCALAPPDATA', str(tmp_path))
    assert capture.config_path(tmp_path / name) == tmp_path / 'CAPCOM' / product / 'config.ini'


@pytest.mark.parametrize(
    ('body', 'masked', 'fixup', 'error'),
    [
        pytest.param('c3', [], None, None, id='single-return'),
        pytest.param('eb028bc1c3', [], None, 'unreachable', id='skipped-operation'),
        pytest.param('eb038d4900c3', [], None, None, id='alignment-only'),
        pytest.param('7501b811223344c3', [], None, 'bad continuation', id='branch-into-operand'),
        pytest.param('90', [], None, 'bad continuation', id='fallthrough-past-end'),
        pytest.param('0f', [], None, 'invalid instruction', id='partial-instruction'),
        pytest.param('b811223344c3', [], 1, None, id='relocated-immediate'),
        pytest.param('b811223344c3', [], 2, 'fixup outside', id='misplaced-fixup'),
        pytest.param('e80b000000c3', [(16, 1)], None, 'masked gap', id='call-to-gap-start'),
        pytest.param('e90b000000', [(15, 2)], None, 'masked gap', id='tail-to-gap-end'),
        pytest.param('e80b000000c3', [(15, 1)], None, None, id='call-just-past-gap'),
    ],
)
def test_analysis_ranges(body, masked, fixup, error):
    pytest.importorskip('pefile')
    pytest.importorskip('iced_x86')

    start = 0x400000
    data = bytes.fromhex(body)
    span = {'va': start, 'fixups': [] if fixup is None else [start + fixup]}
    rows = [{'entry': start, 'end': start + len(data), 'spans': [span]}]
    gaps = [(start + offset, size) for offset, size in masked]
    if error:
        with pytest.raises(ValueError, match=error):
            projection.check_functions(data, rows, gaps)
    else:
        projection.check_functions(data, rows, gaps)


@pytest.mark.parametrize(
    ('resource', 'rver', 'game'),
    [
        pytest.param('02030004', '2030004', '02030003', id='march'),
        pytest.param('02030010', '2030010', '02030008', id='may'),
    ],
)
def test_local_launch(resource, rver, game):
    build = next(b for b in profiles.BUILDS if b.resource == resource)
    assert build.game_version == game
    assert session.launch_line(build, 'local01') == (
        f'addr=127.0.0.1 port=52100 token=local01 DL=http://127.0.0.1:52099/win/ LVer=02.03.000.20170216.0 RVer={rver}'
    )


@pytest.mark.parametrize(
    ('state', 'error'),
    [
        pytest.param([], '52099', id='offline'),
        pytest.param(['52100'], '52099', id='no-download'),
        pytest.param(['52099'], '52100', id='no-login'),
        pytest.param(['DDO', '52100', '52099'], 'DDO.exe', id='already-running'),
        pytest.param(['52100', '52099', '8080'], None, id='ready'),
    ],
)
def test_local_services(state, error):
    if error:
        with pytest.raises(ValueError, match=error):
            session.check_listeners(state)
    else:
        session.check_listeners(state)


@pytest.mark.parametrize(
    ('token', 'accepted'),
    [
        pytest.param('', False, id='empty'),
        pytest.param('a', True, id='shortest'),
        pytest.param('A9' * 10, True, id='longest'),
        pytest.param('b' * 21, False, id='too-long'),
        pytest.param('a b', False, id='space'),
        pytest.param('ç', False, id='non-ascii'),
    ],
)
def test_account_token(token, accepted):
    if accepted:
        assert f' token={token} ' in session.launch_line(profiles.BUILDS[0], token)
    else:
        with pytest.raises(ValueError, match='account token'):
            session.launch_line(profiles.BUILDS[0], token)


@pytest.mark.parametrize(
    ('exit_code', 'expected'),
    [
        pytest.param(0, 'Exit 0x00000000', id='normal'),
        pytest.param(0xC0000005, 'Exit 0xC0000005', id='access-violation'),
    ],
)
def test_monitored_exit(exit_code, expected):
    class Client:
        pid = 123
        returncode = None
        running = True

        def poll(self):
            return self.returncode

        def wait(self, timeout=None):
            if self.running:
                self.running = False
                raise subprocess.TimeoutExpired('DDO.exe', timeout)
            self.returncode = exit_code
            return self.returncode

    log = StringIO()
    result = session.monitor(Client(), log, lambda pid: None, now=lambda: datetime(2026, 12, 15))
    assert result == exit_code
    assert 'pid=123 responding=unknown' in log.getvalue()
    assert log.getvalue().rstrip().endswith(expected)


@pytest.mark.parametrize(
    ('delta', 'message'),
    [
        pytest.param({'source_sha256': []}, 'sidecar', id='wrong-source-type'),
        pytest.param({'entry_rva': '0'}, 'entry RVA', id='non-numeric-entry'),
        pytest.param({'volatile': None}, 'range', id='missing-ranges'),
        pytest.param({'volatile': [0]}, 'range', id='invalid-range-shape'),
        pytest.param({'volatile': [['0', 2]]}, 'range', id='non-numeric-offset'),
        pytest.param({'source_sha256': 'unknown'}, 'unrecognized', id='unknown-source'),
        pytest.param({'entry_rva': 0}, 'OEP', id='other-entry'),
        pytest.param({'run_for': 26}, 'late snapshot', id='runtime-data'),
        pytest.param({'size_of_image': 2}, 'incomplete', id='truncated'),
        pytest.param({'unreadable_pages': 1}, 'incomplete', id='unreadable'),
        pytest.param({'image_sha256': 'wrong'}, 'sidecar', id='wrong-image'),
        pytest.param({'volatile': [[0, -1]]}, 'range', id='negative-length'),
        pytest.param({'volatile': [[0, 0x13C238C + 1]]}, 'range', id='past-end'),
    ],
)
def test_capture_refusal(delta, message):
    build = profiles.BUILDS[1]
    image = bytes(build.oep_rva + 1)
    meta = {
        'source_sha256': build.source,
        'entry_rva': build.oep_rva,
        'unreadable_pages': 0,
        'size_of_image': len(image),
        'image_sha256': hashlib.sha256(image).hexdigest(),
        'volatile': [],
    }
    with pytest.raises(ValueError, match=message):
        capture.rebuild(image, meta | delta)


@pytest.mark.parametrize(
    ('resource', 'version'),
    [
        pytest.param('02030004', '02030010', id='may-data-for-march'),
        pytest.param('02030010', '02030004', id='march-data-for-may'),
        pytest.param('02030010', '', id='empty-version'),
    ],
)
def test_mixed_installation(tmp_path, resource, version):
    build = next(b for b in profiles.BUILDS if b.resource == resource)
    (tmp_path / 'nativePC').mkdir()
    (tmp_path / 'dlinfo').mkdir()
    (tmp_path / 'dlinfo/versionlist').write_text(version, encoding='ascii')
    with pytest.raises(ValueError, match='matching resources'):
        session.check_resources(tmp_path, build)


@pytest.mark.parametrize('redirected', [False, True], ids=['detach-and-repeat', 'refuse-replaced-folder'])
def test_private_staging(tmp_path, redirected):
    game, work = tmp_path / 'game', tmp_path / 'work'
    native = game / 'nativePC'
    for name in ['rom', 'sound', 'UserShader']:
        directory = native / name
        directory.mkdir(parents=True)
        (directory / 'asset').write_bytes(b'original')
    source = game / 'DDO.exe'
    source.write_bytes(b'fixture')
    main(['tools', 'stage', str(game), str(work), '--exe', str(source)])
    assert (work / 'DDO.exe').read_bytes() == source.read_bytes()
    staged = work / 'nativePC'
    (staged / 'UserShader/asset').write_bytes(b'private')
    assert (native / 'UserShader/asset').read_bytes() == b'original'
    assert (staged / 'rom').samefile(native / 'rom')
    if redirected:
        (staged / 'sound').rmdir()
        (staged / 'sound').mkdir()
        with pytest.raises(ValueError, match='original junction'):
            capture.detach(work)
        assert (staged / 'rom').samefile(native / 'rom')
        assert (staged / 'sound').is_dir()
    else:
        main(['tools', 'detach', str(work)])
        main(['tools', 'detach', str(work)])
        assert not (staged / 'rom').exists()
        assert not (staged / 'sound').exists()
    assert (native / 'rom/asset').read_bytes() == b'original'
    assert (staged / 'UserShader/asset').read_bytes() == b'private'
