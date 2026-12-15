"""Verify publication and offline integrity without needing the proprietary inputs."""

import hashlib
import io
import json
import sys

import pytest

if sys.platform != 'win32' or sys.version_info < (3, 14):
    pytest.skip('offline exports use the Windows project interpreter', allow_module_level=True)

import iced_x86 as ix
from compression import zstd

from unpack_pc.cli import main
from unpack_pc.ida_export import waited_x87
from unpack_pc.static import export_one, references
from unpack_pc.tables import table


@pytest.mark.parametrize('suffix', ['.tsv', '.tsv.zst'])
def test_static_table_encoding(tmp_path, suffix):
    name = 'names' + suffix
    lines = [f'{i:#x}\t名前_{i:x}\n' for i in range(512)]
    with table(tmp_path, name, 'entry name') as write:
        for line in lines:
            write(line)
    expected = ('entry\tname\n' + ''.join(lines)).encode('utf-8')
    if suffix == '.tsv.zst':
        buffer = io.BytesIO()
        with zstd.open(buffer, 'wb', level=22) as stream:
            stream.write(expected)
        expected = buffer.getvalue()
    assert (tmp_path / name).read_bytes() == expected


@pytest.mark.parametrize(
    'encoded,expected',
    [
        ('9bdfe0', ix.Code.FNSTSW_AX),
        ('9bd93c24', ix.Code.FNSTCW_M2BYTE),
        ('9bddbd60ffffff', ix.Code.FNSTSW_M2BYTE),
        ('9bdd7108', ix.Code.FNSAVE_M108BYTE),
        ('9b66dd7108', ix.Code.FNSAVE_M94BYTE),
        ('', None),
        ('9b', None),
        ('9bdd', None),
        ('9bdfe090', None),
        ('dfe0', None),
        ('9b90', None),
        ('9b9bdfe0', None),
        ('f03302', None),
        ('cd36ca', None),
        ('0f2624', None),
    ],
)
def test_waited_x87_pair_must_consume_one_whole_item(encoded, expected):
    raw = bytes.fromhex(encoded)
    op = waited_x87(raw, 0x401000)
    if expected is None:
        assert op is None
    else:
        assert (op.ip, op.next_ip, op.code) == (0x401001, 0x401000 + len(raw), expected)


@pytest.mark.parametrize(
    'case', ['intact', 'missing', 'extra', 'tampered', 'truncated', 'rows', 'duplicate', 'empty', 'invalid']
)
def test_offline_verification(tmp_path, case):
    path = tmp_path / 'functions.tsv.zst'
    payload = zstd.compress(b'entry\tname\n0x0\tzero\n0x10\tother\n')
    path.write_bytes(payload)
    record = dict(
        path=path.name, bytes=len(payload), sha256=hashlib.sha256(payload).hexdigest(), rows=3 if case == 'rows' else 2
    )
    line = json.dumps(record) + '\n'
    manifest = {'duplicate': line * 2, 'empty': '', 'invalid': '{}'}.get(case, line)
    (tmp_path / 'manifest.jsonl').write_text(manifest, encoding='utf-8')
    if case == 'extra':
        (tmp_path / 'stale.tsv').touch()
    elif case == 'tampered':
        path.write_bytes(bytes(len(payload)))
    elif case == 'truncated':
        path.write_bytes(payload[:-1])
    elif case == 'missing':
        path.unlink()
    args = ['tools', 'verify', str(tmp_path)]
    if case == 'intact':
        main(args)
    else:
        with pytest.raises(SystemExit) as exc:
            main(args)
        assert exc.value.code == 1


@pytest.mark.parametrize(
    'build,images',
    [
        ('01010004', {'game': 'game-01010004', 'launcher': 'launcher-1.1', 'boot': 'boot-01010004'}),
        ('Benchmark', {'': 'benchmark'}),
        ('02030004', {'game': 'game-02030004', 'boot': 'boot-02030004'}),
        ('02030010', {'game': 'game-02030010', 'boot': 'boot-02030010'}),
        ('Launchers', {'__ddo_launcher': 'launcher-2.2', 'ddo_launcher': 'launcher-2.3'}),
    ],
)
def test_export_publishes_one_independent_set(tmp_path, monkeypatch, build, images):
    def write_image(root, out, key, image):
        out.mkdir(parents=True, exist_ok=True)
        (out / 'references.tsv').write_text(f'image\n{key}\n', encoding='utf-8')

    monkeypatch.setattr('unpack_pc.static.export_one', write_image)
    main(['tools', 'export', str(tmp_path), '--build', build, '--out', str(tmp_path)])
    target = tmp_path / f'PC_{build}' / 'pe-dumps'
    assert list(tmp_path.iterdir()) == [target.parent]
    assert list(target.parent.iterdir()) == [target]
    assert {p for p in target.rglob('references.tsv')} == {target / folder / 'references.tsv' for folder in images}
    for folder, key in images.items():
        assert (target / folder / 'references.tsv').read_text().splitlines() == ['image', key]
    main(['tools', 'verify', str(target)])


@pytest.mark.parametrize('build', ['01010004', 'Benchmark', '02030004', '02030010', 'Launchers'])
@pytest.mark.parametrize('existing', [True, False])
def test_export_never_publishes_an_incomplete_set(tmp_path, existing, build):
    target = tmp_path / f'PC_{build}' / 'pe-dumps'
    if existing:
        target.mkdir(parents=True)
        (target / 'keep').write_bytes(b'original')
    with pytest.raises(SystemExit) as exc:
        main(['tools', 'export', str(tmp_path), '--build', build, '--out', str(tmp_path)])
    assert exc.value.code == 1
    assert list(tmp_path.iterdir()) == ([target.parent] if existing else [])
    if existing:
        assert (target / 'keep').read_bytes() == b'original'


def test_season_one_export_rejects_replaced_historical_exe(tmp_path):
    root = tmp_path / 'PC_DDON_01010004_2015_10_15'
    root.mkdir()
    image = root / 'DDO_v1.1.0_unpacked.exe'
    image.write_bytes(b'unknown client')
    (root / 'DDO_v1.1.0_unpacked.exe.i64').write_bytes(b'unknown database')
    with pytest.raises(ValueError, match='Season 1 analysis EXE'):
        export_one(tmp_path, tmp_path / 'out', 'game-01010004', image)
    assert not (tmp_path / 'out').exists()


@pytest.mark.parametrize('overlap', [True, False])
def test_reference_owners_and_exact_targets(tmp_path, overlap):
    analysis = tmp_path / 'analysis'
    ida = tmp_path / 'ida'
    analysis.mkdir()
    ida.mkdir()
    (analysis / 'imports.tsv').write_bytes(b'header\n0\tA.dll\t0\t0x80\t2\t\n')
    (analysis / 'strings.tsv.zst').write_bytes(zstd.compress(b'header\n0\t0x88\tascii\ttext\n'))
    chunks = b'header\n0x0\t0x0\t0x4\t-\n0x8\t0x0\t0x4\t-\n'
    if overlap:
        chunks += b'0x2\t0x2\t0x6\t-\n'
    (ida / 'chunks.tsv.zst').write_bytes(zstd.compress(chunks))
    edges = b'header\n0x0\t0x80\tdata\t1\t0\n0x4\t0x88\tdata\t1\t0\n0x2\t0x89\tdata\t1\t0\n0x2\t0x88\tcode\t1\t0\n'
    (ida / 'xrefs.tsv.zst').write_bytes(zstd.compress(edges))
    if overlap:
        with pytest.raises(ValueError, match='overlap'):
            references(tmp_path)
        return
    references(tmp_path)
    assert (tmp_path / 'references.tsv').read_text(encoding='utf-8').splitlines()[1:] == [
        '0x0,0x8\t0x0\t0x80\timport\tA.dll!#2',
        '\t0x4\t0x88\tascii\ttext',
    ]
