"""Known PC builds and runtime section checks."""

import hashlib
import struct
from dataclasses import dataclass


@dataclass(frozen=True)
class Build:
    resource: str
    game_version: str | None
    oep_rva: int
    import_slots: int
    source: str
    rebuilt: str
    before_split: str | None = None
    filename: str = 'DDO.exe'

    @property
    def rver(self):
        # Launcher 0x433e80 formats the last resource version with unpadded %X.
        return format(int(self.resource, 16), 'X')


# Both installations shipped the same launcher. The command-line LVer comes from
# its formatter at 0x401d40, independently of the two exe_version rows.
LVER = '02.03.000.20170216.0'
LAUNCHER_VERSION = '02030001'
BUILDS = (
    Build(
        '02030004',
        '02030003',
        0x13C00AB,
        734,
        'b36a542d314e8b65b145ba4fb6f5c685bfc37fdb4895f4e414315f6bd4ff8a05',
        '90c2b70c121dd9929afc20809ebb0e9e5127e0f2fde45f4fe86187dd243717b6',
    ),
    Build(
        '02030010',
        '02030008',
        0x13C238B,
        728,
        'aaeb752a993050ffa2de71ebbfdd7f282490440447b703aa17e4d24b49acc51b',
        'fb06591e2c5eccd04fda7e21fe0bf620aa7866492401538a7ef8de5a16ff6c15',
        '72211e906a50a202c3ee5efa869551a01bc8923d86a00f22ab85b78d47939e2d',
    ),
)
SEASON1 = Build(
    '01010004',
    None,
    0x122450B,
    672,
    'ef6ca484d217a2e01aa21e0756a215d77c88c324c78adc7438dee75d426ec853',
    '882e0d9a6ca7b3996e0092bed26b93a919a46fbc79e397b3a74983bfbec3f9dd',
    'b710895da9f3a51ad94c2deb1ef7ce0e687cea272f613a0bcf386eecfeaeaf24',
)
BENCHMARK = Build(
    'Benchmark',
    None,
    0x11B9BD6,
    656,
    '93cb5d9377de1e45e79b0393df99d0dbb823a78c8348eb55327a9f6df9e64e8e',
    'a83415caf176c235728dd17ac2c7435109c025dd3ec07b5f19625aa73ce3b948',
    '52fba01e41818a40d33178d22e1a3be05ed7eadc5e9f1676262c229bd13af03e',
    filename='Dragon’s Dogma Online Benchmark.exe',
)
PACKED = {build.source: build for build in (*BUILDS, SEASON1, BENCHMARK)}
RUNNABLE = {build.rebuilt: build for build in PACKED.values()}


@dataclass(frozen=True)
class Launcher:
    version: str
    tail_pages: int
    size: int
    url_offset: int
    source: str
    view: str
    rebuilt: str
    local: str


# The signed 2.3 launcher changed 500 bytes in the last two .rdata pages,
# 2.2 changed 108 in its last page. Both start writing at RVA page 0xCA1000.
LAUNCHERS = (
    Launcher(
        '2.3',
        2,
        33071104,
        0x9437B8,
        '9018063f9f0b2546847f9199b904a475eb14e68772f5a3437e8d8618d63f4644',
        'a029dcc14d9cd53f5e28c679199057d491e35d8c2a2b4f1411f5733d3828930e',
        '2861aeec3e31bd715158f5fe6263f3dc0bb754149b51885ba5b459264a82bfce',
        'f7f1758334b37eb923f87cf12ae982b4bf41548273655955e66b22e696a44ce9',
    ),
    Launcher(
        '2.2',
        1,
        33087488,
        0x9427B8,
        '58f93c9f513a12020e7e6a815ccf1607defd0a126b2dc7398c4d12b7fc953427',
        'ea2435caa6009a19b4ff92560c3082ba88d7924326b555509d15ea13ccd2b433',
        'fadb9a062ee65d60aa9f4a5254a7986bb7f5540ac87b0a2943e10a71d37c98ce',
        'a3c9cd4ad7a628fdcf1026dccd15d83c0836e5e8220539325ac08c509e24d250',
    ),
    Launcher(
        '1.1',
        2,
        33128448,
        0x9408A8,
        '9c8a84b0868c33f7a2c545d81e597c9072446bd70069ae2d8f6455ce6dcc74af',
        '154f8364d879a47c0b662560fca1b48c802d5cb69b693f460e33b7e0d4ee1603',
        '3c61d97561d4212aafe1aee2f09b1f796d15eee46f56f69c94306ed31884cb0d',
        'b7dd982355fab2d87160a432e9fcbc065d3c68524b1cda0326a586483d9ca08d',
    ),
)
PACKED_LAUNCHERS = {item.source: item for item in LAUNCHERS}
LAUNCHER_VIEWS = {item.view: item for item in LAUNCHERS}
BOOT = {
    '01010004': 'bf2c6b20fae241699f5966baa24923baf167b607f1ab345c33ca7778394e9e2d',
    '02030004': '982d5142339b158f60f9e8c90a5c3b2ecc8c2013e023f8969ddf6e9166876701',
    '02030010': '1404b852fb17b26e08bdb1bb9c0ec1ea6fe39250f3f91284d946417579cac5ce',
}


@dataclass(frozen=True)
class Boot:
    resource: str
    entry_rva: int
    pair_rva: int
    view: str


BOOT_BUILDS = (
    Boot('02030004', 0x6C72A, 0xB6480, 'ff3b73d72d5bc42c582be9ba2438e5c682d73fc0b6804a413704a7e71f9111a7'),
    Boot('02030010', 0x6C8C0, 0xB62E0, 'f5bbf07921fb6c188a496eac4704471bcec7bcec38389c1594af437403a7dd83'),
    Boot('01010004', 0x6C92A, 0xB9480, '3facb38be2f860b0139d147ed650d07f07900f7688534e059071624b03924f35'),
)
PACKED_BOOT = {BOOT[b.resource]: b for b in BOOT_BUILDS}
BOOT_VIEWS = {b.view: b for b in PACKED_BOOT.values()}


def split_tail(data, pe, *, cut, pages):
    """Split only the measured writable end of .rdata. Keep CRT tables read-only."""
    ((_, start, size, raw, disk_size, header),) = [s for s in pe.sections if s[0] == '.rdata']
    end = pe.sec_table + pe.nsec * 40
    prefix = cut - start
    if (
        start != raw
        or size != disk_size
        or size - prefix != pages * 4096
        or prefix <= 0
        or cut % 4096
        or pages < 1
        or end + 40 > struct.unpack_from('<I', data, pe.opt + 60)[0]
        or any(data[end : end + 40])
    ):
        raise ValueError('unexpected header space or .rdata layout')
    out = bytearray(data)
    out[header + 40 : end + 40] = data[header:end]
    struct.pack_into('<H', out, pe.nt + 6, pe.nsec + 1)
    struct.pack_into('<III', out, header + 8, prefix, start, prefix)
    (flags,) = struct.unpack_from('<I', data, header + 36)
    struct.pack_into(
        '<8sIIIIIIHHI',
        out,
        header + 40,
        b'.rdtail',
        size - prefix,
        cut,
        disk_size - prefix,
        cut,
        0,
        0,
        0,
        0,
        flags | 0x80000000,
    )
    return bytes(out)


def writable_tail(data, pe, pages):
    start, size = next(s[1:3] for s in pe.sections if s[0] == '.rdata')
    return split_tail(data, pe, cut=start + size - 4096 * pages, pages=pages)


def join_tail(data, pe):
    """Undo split_tail on a verified runnable to restore its original IDA input."""
    header = next(row[5] for row in pe.sections if row[0] == '.rdata')
    end = pe.sec_table + pe.nsec * 40
    size = sum(row[2] for row in pe.sections if row[0] in ('.rdata', '.rdtail'))
    out = bytearray(data)
    struct.pack_into('<H', out, pe.nt + 6, pe.nsec - 1)
    for offset in (8, 16):
        struct.pack_into('<I', out, header + offset, size)
    out[header + 40 : end] = data[header + 80 : end] + bytes(40)
    return bytes(out)


def finish(data, pe, build):
    """Verify the unmodified rebuild before applying measured startup fixes."""
    if build.before_split:
        if hashlib.sha256(data).hexdigest() != build.before_split:
            raise ValueError('unexpected image before .rdtail split. Check capture timing and both IATs')
        # Earliest measured write per build: benchmark 0x1b26d16, 1.1 0x1b8beb1, May 0x1ec37c6.
        data = writable_tail(data, pe, 3 if build in (BENCHMARK, SEASON1) else 2)
        if build == SEASON1:
            # Later clients share an incompatible save file.
            data = data.replace(b'savedata.dat\0', b'savedata.s01\0', 1)
    if hashlib.sha256(data).hexdigest() != build.rebuilt:
        raise ValueError('unexpected rebuilt image. Check OEP timing, volatile bytes and both IATs')
    return data
