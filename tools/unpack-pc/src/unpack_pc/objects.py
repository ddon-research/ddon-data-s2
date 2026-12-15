"""Additional same-build witnesses for the two pinned DDON 2.3 static views."""

import struct

import iced_x86 as ix


def word(value):
    return struct.pack('<I', value)


def push(value):
    return b'\x68' + word(value)


def transfer(site, target, opcode=b'\xe8'):
    return opcode + struct.pack('<i', target - site - 5)


def verify(ok, va):
    if not ok:
        raise ValueError(f'unexpected DDON object fragment at {va:#x}')


class ObjectViews:
    def callback_chains(self, offset, called):
        # The continuation for the one missing call is unique in each input.
        special = 0x53E230 if self.may else 0x53DFE0
        callbacks = [special + i * 48 for i in range(5)]
        entries = [
            0x17AB680,
            0x17AB6B0,
            0x17AB6E0,
            0x17AB710,
            0x17ABE00,
            0x17ABE50,
            0x17ABE80,
            0x17ABEB0,
            0x17AC6F0,
            0x17AC720,
            0x17AC750,
            0x17AC780,
        ]
        callbacks.extend(a + (0x22D0 if self.may else 0) for a in entries)
        for a in callbacks:
            self.function(a, 40)
            for i in range(0, 40, 5):
                site = a + i
                block = self.target(site)
                sources = [block]
                if a < special + 240 and i == offset:
                    marker = push(site + 5) + b'\xe9'
                    pos = self.source.find(marker)
                    verify(pos >= 0 and self.source.find(marker, pos + 1) == -1, site)
                    block = 0x400000 + pos
                    verify(self.target(block + 5) == called, block)
                    sources.append(block)
                if i < 35:
                    verify(self.read(block, 5) == push(site + 5), block)
                    code = transfer(site, self.target(block + 5))
                else:
                    tail = 0x11316E0 if self.may else 0x112F400
                    verify(self.read(block, 6) == push(tail) + b'\xc3', block)
                    code = transfer(site, tail, b'\xe9')
                self.span(site, code, sources)

    def objects(self):
        self.offset = 0x22E0 if self.may else 0
        self.field_copies()
        self.init_fields()
        self.registrations()
        self.small_objects()
        self.buffer_methods()
        self.block_reader()
        self.block_writer()
        self.stream_input()
        self.stream_output()
        self.length_query()
        self.digest()
        self.transform()
        self.paired_loops()
        self.related_entries()
        self.import_groups()
        self.related_callees()
        self.lookup_methods()
        self.long_loop()
        self.round_helpers()
        self.table_setup()
        self.forward_loop()
        self.copy_thunks()

    def copy_thunks(self):
        # The preceding field wrappers call these aligned tail entries.
        # In May two of their pushed destinations live in masked gaps.
        target = 0x17BBDB0 if self.may else 0x17B9AE0
        for i in range(4):
            entry = 0x115A110 + self.offset + 48 * i
            caller = next(row for row in self.functions if row['entry'] == entry - 32)
            code = bytes.fromhex(caller['spans'][0]['analysis'])
            verify(code.endswith(transfer(entry - 32 + len(code) - 5, entry)), entry)
            raw, dest, sources = self.pieces(entry, 0)
            verify(dest is None and raw == push(target) + b'\xc3', entry)
            self.function(entry, 5)
            self.span(entry, transfer(entry, target, b'\xe9'), sources)

    def field_copies(self):
        for a, field, hops, tail in [
            (0x1159520, 0x464, (2, 0), (2, 2)),
            (0x1159560, 0x674, (2, 0), (2, 0)),
            (0x1159860, 0x884, (0, 3), (1, 0)),
        ]:
            a += self.offset
            self.function(a, 43)
            self.direct(a, bytes.fromhex('56578b7c240c8bf18bcf'), 0, 0x1156720 + self.offset)
            self.direct(a + 15, push(0x210) + b'\x8d\x8e' + word(field) + b'\x51\x57', hops[self.may])
            raw, _, sources = self.pieces(a + 33, tail[self.may])
            verify(raw.startswith(b'\x83\xc4\x0c') and raw.endswith(bytes.fromhex('8d642408ff6424f8')), a + 33)
            self.span(a + 33, bytes.fromhex('83c40c8bc75f5ec20400'), sources)

    def init_fields(self):
        a = 0x115A030 + self.offset
        self.function(a, 190)
        init = '6a006a008d4c2410'
        store = '508bcf'
        for off, args, hops in (
            (0, '81ec14020000576a008bf96a008d4c2410', (3, 0)),
            (22, store, (0, 1)),
            (30, init, (0, 0)),
            (43, store, (1, 1)),
            (51, 'ffb424200200008d4c240c', (0, 0)),
            (67, store, (0, 0)),
            (75, init, (0, 0)),
            (88, store, (0, 1)),
            (96, 'ffb4241c0200008bcf', (0, 0)),
            (110, '8b8c241c020000', (0, 0)),
            (122, '894424048d442404508bcf', (1, 2)),
            (138, init, (1, 0)),
            (151, store, (0, 0)),
            (159, init, (0, 1)),
            (172, store, (0, 0)),
        ):
            self.direct(a + off, bytes.fromhex(args), hops[self.may])
        raw, _, sources = self.pieces(a + 180, int(not self.may))
        verify(raw.endswith(bytes.fromhex('81c4140200008d64240cff6424f4')), a + 180)
        self.span(a + 180, bytes.fromhex('5f81c414020000c20800'), sources)

    def registrations(self):
        for march, size, hops in [(0x190B4A0, 0xF08, (0, 3)), (0x191BB00, 0x118, (2, 0))]:
            a = march + (0x3040 if self.may else 0)
            self.function(a, 53)
            raw, target, sources = self.pieces(a, hops[self.may])
            verify(raw[:11] == b'\x6a\x00' * 3 + push(size) and raw[26:] == push(a + 31), a)
            self.span(a, raw[:26] + transfer(a + 26, target), sources, [12, 17, 22])
            raw, target, sources = self.pieces(a + 31, 0)
            verify(raw[5:7] == b'\xc7\x05' and raw[15:] == push(a + 51), a + 31)
            self.span(a + 31, raw[:15] + transfer(a + 46, target), sources, [1, 7, 11])
            verify(self.read(a + 51, 2) == b'\xeb\xd0', a + 51)
            raw, _, sources = self.pieces(a + 5, 0)
            verify(raw.endswith(bytes.fromhex('8d642404ff6424fc')), a + 5)
            self.span(a + 51, b'\x59\xc3', [a + 5] + sources)

    def small_objects(self):
        shift = 0x22D0 if self.may else 0
        a = 0x17AAD50 + shift
        self.function(a, 34)
        self.condition(a, '8b44240485c0', 5, a + 12)
        verify(self.read(a + 8, 2) == b'\xeb\x65', a + 8)
        self.fixed(a + 8, '83c8ffc3', a + 0x6F)
        self.direct(a + 12, bytes.fromhex('ff742410' * 3 + '50'), 2 if self.may else 0)
        verify(self.read(a + 30, 2) == b'\xeb\xf1', a + 30)
        self.fixed(a + 30, '83c410c3', a + 17)
        for off, length, hops in [(0x30, 19, int(self.may)), (0x50, 7, 0)]:
            site = a + off
            self.function(site, length)
            raw, _, sources = self.pieces(site, hops)
            verify(raw.startswith(b'\xc7\x01') and len(raw) == length + 7, site)
            self.span(site, raw[:-8] + b'\xc3', sources, [2])
        site = a + 0x60
        self.function(site, 25)
        self.lookup(site)
        self.virtual(site + 10, '8b1083c4048bc8ff742404', '6234')
        verify(self.read(site + 24, 1) == b'\xc3', site + 24)
        site = a + 0x80
        self.function(site, 34)
        raw, _, sources = self.pieces(site, 0 if self.may else 4)
        verify(raw[:5] == bytes.fromhex('f644240401') and push(site + 16) in raw and word(site + 28) in raw, site)
        self.span(site, raw[:5] + bytes.fromhex('568bf1c706') + raw[16:20] + b'\x74\x0c', sources, [10])
        self.release_field(site + 16, '56')
        self.fixed(site + 28, '8bc65ec20400', site + 28, 1)
        self.allocator(0x17ACCE0 + shift)
        self.selector(0x17ACD20 + shift)

    def lookup(self, site):
        raw, target, sources = self.pieces(site, 0)
        verify(raw[5:] == push(site + 10), site)
        self.span(site, raw[:5] + transfer(site + 5, target), sources, [1])

    def allocator(self, a):
        self.function(a, 57)
        self.lookup(a)
        raw, _, sources = self.pieces(a + 10, 0 if self.may else 2)
        verify(raw[20:] == push(a + 33) + b'\xff\x62\x20', a + 10)
        self.span(a + 10, raw[:20] + b'\xff\x52\x20', sources, [9])
        self.condition(a + 33, '85c0', 4, a + 54, stub=a - 93)
        raw, _, sources = self.pieces(a + 37, 0)
        verify(len(raw) == 24 and raw.startswith(b'\xc7\x00'), a + 37)
        self.span(a + 37, raw[:16] + b'\xc3', sources, [2])
        self.fixed(a + 54, '33c0c3', a - 72)

    def selector(self, a):
        self.function(a, 66)
        self.condition(a, '56578b7c24108bc78bf12d80000000', 4, a + 27)
        self.condition(a + 17, '83e840', 4, a + 27)
        self.condition(a + 22, '83e840', 5, a + 61)
        self.direct(a + 27, b'', 0)
        self.direct(a + 32, bytes.fromhex('8d460450ff7424108bce57'), 2 if self.may else 0)
        raw, dest, sources = self.pieces(a + 48, 0)
        verify(raw[2:] == push(a + 55), a + 48)
        self.span(a + 48, b'\x8b\xce' + transfer(a + 50, dest), sources)
        self.fixed(a + 55, '89be14010000')
        self.fixed(a + 61, '5f5ec20800', a + 61, 2 if self.may else 1)

    def fixed(self, site, code, stub=None, hops=0):
        stub = site if stub is None else stub
        raw, dest, sources = self.pieces(stub, hops)
        if stub != site:
            verify(self.read(site, 2) == struct.pack('<Bb', 0xEB, stub - site - 2), site)
            sources.insert(0, stub)
        body = bytes.fromhex(code)
        if dest is not None:
            verify(dest == site + len(body), site)
        else:
            verify(raw[-4:-1] == b'\xff\x64\x24' and raw[-1] in (0xFC, 0xF8, 0xF4, 0xF0), site)
        self.span(site, body, sources)

    def condition(self, site, prefix, cc, taken, stub=None, wide=False, fixups=()):
        # Both endpoints of the conditional must be visible in this image.
        stub = site if stub is None else stub
        prefix = bytes.fromhex(prefix)
        end = site + len(prefix) + (6 if wide else 2)
        if stub != site:
            verify(self.read(site, 2) == struct.pack('<Bb', 0xEB, stub - site - 2), site)
        for hops in range(40):
            raw, dest, sources = self.pieces(stub, hops)
            if dest == end and raw[-6:-4] == bytes([15, 128 + cc]):
                block = sources[-1]
                branch = next(
                    i
                    for i in ix.Decoder(32, self.read(block, 1024), ip=block)
                    if i.flow_control == ix.FlowControl.CONDITIONAL_BRANCH
                )
                verify(branch.near_branch_target == taken, site)
                break
            if dest is None:
                verify(push(end) in raw and word(taken) in raw and bytes([15, 64 + cc]) in raw, site)
                break
        else:
            raise ValueError(f'no conditional witness at {site:#x}')
        if stub != site:
            sources.insert(0, stub)
        branch = (
            bytes([15, 128 + cc]) + struct.pack('<i', taken - end)
            if wide
            else struct.pack('<Bb', 112 + cc, taken - end)
        )
        if fixups:
            verify(raw.startswith(prefix), site)
        self.span(site, prefix + branch, sources, fixups)

    def virtual(self, site, prefix, operand, stub=None):
        prefix = bytes.fromhex(prefix)
        suffix = bytes.fromhex(operand)
        end = site + len(prefix) + 1 + len(suffix)
        stub = stub or site
        for hops in range(7):
            raw, dest, sources = self.pieces(stub, hops)
            if dest is None:
                break
        verify(raw.endswith(push(end) + b'\xff' + suffix), site)
        self.span(site, prefix + b'\xff' + bytes([suffix[0] - 16]) + suffix[1:], sources)

    def release_field(self, site, reg='52'):
        raw, _, sources = self.pieces(site, {0x1149695: 2, 0x114AB19: 1, 0x17AADE0: 1}.get(site, 0))
        verify(raw[:2] == b'\x8b\x0d' and raw.endswith(push(site + 12) + b'\xff\x60\x34'), site)
        self.span(site, raw[:6] + bytes.fromhex(reg + '8b01ff5034'), sources, [2])

    def buffer_methods(self):
        a = 0x1149540 + self.offset
        self.function(a, 44)
        self.condition(a, '8b4424043b81f80e0000', 3, a + 18)
        self.fixed(a + 12, '8981f80e0000')
        self.condition(a + 18, '8b91f00e000085d2', 4, a + 41)
        self.virtual(a + 28, 'ffb1f80e00008b028bca', '6044')
        self.fixed(a + 41, 'c20400', a + 5)
        self.buffer_resize(0x1149650 + self.offset)
        self.buffer_seek(0x1149230 + self.offset)
        self.buffer_flush(0x11487B0 + self.offset)

    def buffer_resize(self, a):
        self.function(a, 154)
        self.condition(a, '578bf983bff00e000000', 4, a + 150, wide=True)
        self.condition(a + 16, '8b87000f00000387040f0000538b9ff40e0000035c240c3bc3', 3, a + 143)
        self.condition(a + 43, '8b470448', 4, a + 59)
        self.condition(a + 49, '48', 5, a + 91, stub=a + 5)
        self.virtual(a + 52, '8b07', '602c')
        verify(self.read(self.target(a + 10), 6) == push(a + 91) + b'\xc3', a + 10)
        self.span(a + 57, b'\xeb\x20', [a + 10, self.target(a + 10)])
        self.condition(a + 59, '8b97fc0e000085d2', 4, a + 91)
        self.release_field(a + 69)
        self.fixed(a + 81, 'c787fc0e000000000000')
        self.virtual(a + 91, '8b8f040f000033d28bc3f7f1560fafc18b8ff00e00008987000f00008b31', '6624')
        self.virtual(a + 124, '8b8f000f00002bc8518b8ff00e0000', '6650')
        verify(self.read(a + 142, 1) == b'\x5e', a + 142)
        self.fixed(a + 143, '899ff40e00005b')
        self.fixed(a + 150, '5fc20400', a + 24)

    def buffer_seek(self, a):
        self.function(a, 201)
        self.virtual(a, '578bf98b078b401c', 'e0')
        self.condition(a + 10, '84c0', 5, a + 20, stub=a + 5)
        self.fixed(a + 14, '33c05fc20800', hops=int(self.may))
        self.condition(a + 20, '83bff00e000000', 4, a + 14)
        self.condition(a + 29, '8b44240c5633f62bc6', 4, a + 70)
        self.condition(a + 40, '48', 4, a + 58, stub=a + 34)
        verify(self.read(a + 43, 3) == b'\x48\x75\x23', a + 43)
        for offset in (46, 58):
            raw, _, sources = self.pieces(a + offset, 0)
            verify(raw[10:] == push(a + 74) + b'\xc3', a + offset)
            self.span(a + offset, raw[:10] + bytes([0xEB, 74 - offset - 12]), sources)
        self.fixed(a + 74, '33c085f60f48f0')
        self.condition(a + 81, '8b8f000f00003bf1', 2, a + 103)
        self.condition(a + 91, '8b87040f000003c13bc6', 7, a + 188)
        self.condition(a + 103, '8b470448', 4, a + 121)
        self.condition(a + 109, '48', 5, a + 153, stub=a + 51)
        self.virtual(a + 112, '8b078bcf', '602c')
        verify(self.read(self.target(a + 63), 6) == push(a + 153) + b'\xc3', a + 63)
        self.span(a + 119, b'\xeb\x20', [a + 63, self.target(a + 63)])
        self.condition(a + 121, '8b97fc0e000085d2', 4, a + 153)
        self.release_field(a + 131)
        self.fixed(a + 143, 'c787fc0e000000000000')
        self.virtual(a + 153, '8b8f040f000033d28bc6f7f16a000fafc18b8ff00e00008987000f00008b1150', '624c')
        self.fixed(a + 188, '89b7f40e00008bc65e5fc20800', hops=0 if self.may else 2)

    def buffer_flush(self, a):
        self.function(a, 204)
        self.virtual(a, '568bf18b068b4018', 'e0')
        self.condition(a + 10, '84c0', 4, a + 202, wide=True)
        self.condition(a + 18, '83bef00e000000', 4, a + 202, wide=True)
        self.condition(a + 31, '8b8ef80e00008b96000f00003bca', 6, a + 127)
        self.condition(a + 47, '573bd1', 3, a + 68)
        self.condition(a + 52, '8b86040f000003c23bc8', 7, a + 68)
        block = self.target(a + 5)
        verify(self.read(block, 8) == b'\x2b\xca' + push(a + 83) + b'\xc3', block)
        self.span(a + 64, bytes.fromhex('2bcaeb0f'), [a + 5, block])
        self.condition(a + 68, '8bbe040f00008d04173bc1', 3, a + 126)
        self.fixed(a + 81, '8bcf', a + 23)
        self.condition(a + 83, '85c9', 4, a + 126, stub=a + 36)
        self.condition(a + 87, '8b86fc0e000085c0', 4, a + 126)
        self.direct(a + 97, bytes.fromhex('5150508d4e08'), 2 if self.may else 0, 0x1158E30 + self.offset)
        self.virtual(a + 108, '8b8ef00e0000508b11ffb6fc0e0000', '6240')
        verify(self.read(a + 126, 1) == b'\x5f', a + 126)
        self.condition(a + 127, '8b96fc0e000085d2', 4, a + 159)
        self.release_field(a + 137)
        self.fixed(a + 149, 'c786fc0e000000000000')
        self.virtual(a + 159, '8b8ef00e00008b01', '602c')
        self.virtual(a + 170, '8b8ef00e00008b01', '6024')
        raw, _, sources = self.pieces(a + 181, 3 if self.may else 0)
        target = 0x1159A30 + self.offset
        verify(raw.endswith(push(target) + b'\xc3') and self.read(a + 202, 2) == b'\x5e\xc3', a + 181)
        self.span(a + 181, raw[:15] + b'\x5e' + transfer(a + 197, target, b'\xe9'), sources)

    def block_reader(self):
        a = 0x11583F0 + self.offset
        self.function(a, 135)
        # The short branches point at five-byte stubs on either side of the loop.
        for offset in (4, 8, 12, 17, 23, 34, 41, 44, 47, 64, 72, 75, 79, 84, 89, 101, 115, 121, 129):
            site = a + offset
            verify(self.read(site, 1) == b'\xeb', site)
            stub = site + 2 + struct.unpack('b', self.read(site + 1, 1))[0]
            raw, dest, sources = self.pieces(stub, 0)
            verify(dest == site + len(raw), site)
            self.span(site, raw, [stub] + sources)
        for offset, stub, cc, taken in [(14, -107, 4, 128), (37, -82, 2, 68), (98, -22, 4, 117), (123, 154, 5, 32)]:
            self.condition(a + offset, '', cc, a + taken, stub=a + stub)
        for offset, stub, taken in [(27, -92, 32), (66, -57, 117)]:
            block = self.target(a + stub)
            verify(self.read(block, 6) == push(a + taken) + b'\xc3', block)
            self.span(a + offset, bytes([0xEB, taken - offset - 2]), [a + stub, block])
        self.fixed(a + 52, 'bd08000000')
        for offset in [57, 91, 107]:
            self.direct(a + offset, b'', 0)
        self.fixed(a + 132, 'c20c00', a + 164)

    def block_writer(self):
        a = 0x1158E30 + self.offset
        self.function(a, 151)
        self.condition(a, '83ec08568b742418894c24048d460783e0f88944240885f6', 4, a + 144)
        self.fixed(a + 26, '538b5c2418558b6c241857', hops=3 if self.may else 0)
        self.condition(a + 37, '83fe08', 2, a + 75)
        self.direct(a + 42, bytes.fromhex('8b450089038b45048943048d43045053bf08000000'), 0)
        raw, _, sources = self.pieces(a + 68, 0)
        verify(raw == bytes.fromhex('83c50803df') + push(a + 129) + b'\xc3', a + 68)
        self.span(a + 68, raw[:5] + b'\xeb\x36', sources)
        self.direct(a + 75, bytes.fromhex('56555389742430'), 4 if self.may else 0)
        self.direct(a + 87, bytes.fromhex('b8080000002bc6508d3c1e6a0057'), 2 if self.may else 0)
        self.direct(a + 106, bytes.fromhex('8b4c242883c4188d43045053'), 2 if self.may else 0)
        self.fixed(a + 123, '8bdf03ee8bfe', hops=int(self.may))
        self.condition(a + 129, '8b4c24102bf7', 5, a + 37)
        self.fixed(a + 137, '8b4424145f5d5b', hops=int(not self.may))
        self.fixed(a + 144, '5e83c408c20c00', hops=1)

    def length_query(self):
        a = 0x11595A0 + self.offset
        self.function(a, 29)
        self.direct(a, bytes.fromhex('568bf1'), 0)
        self.condition(a + 8, '83f80b', 6, a + 25)
        self.direct(a + 13, b'\x8b\xce', 0)
        self.fixed(a + 20, '83e80b5ec3', hops=int(not self.may))
        verify(self.read(a + 25, 4) == bytes.fromhex('33c05ec3'), a + 25)

    def stream_input(self):
        a = 0x13FC580 + (0x22D0 if self.may else 0)
        self.function(a, 141)
        self.condition(a, '53558b6c24148bd983fd10', 12, a + 136)
        self.fixed(a + 13, '568b742414578b7c24142bfe897c2414c1ed04', hops=3 if self.may else 0)
        self.direct(a + 32, bytes.fromhex('8d043750568bcb'), int(self.may))
        self.fixed(a + 44, '8d470103c68d93e90e0000bf040000008d642400', hops=int(not self.may))
        self.condition(a + 64, '0fb64aff3048ff0fb60a30080fb64a013048010fb64a023048028d52048d40044f', 5, a + 64)
        self.condition(a + 99, 'f30f7e068b7c2414660fd683e80e0000f30f7e460883c610660fd683f00e00004d', 5, a + 32)
        self.fixed(a + 134, '5f5e', a + 8)
        self.fixed(a + 136, '5d5bc20c00', hops=1 if self.may else 2)

    def stream_output(self):
        a = 0x13FCA80 + (0x22D0 if self.may else 0)
        self.function(a, 190)
        self.condition(a, '518b442410890c2483f810', 12, a + 186, wide=True)
        self.fixed(a + 17, '535556c1e804578b7c24188d91e90e00008b4c241c894424208d9b00000000')
        self.fixed(a + 48, '8be98d71028bc72befbb040000008bff', hops=2 if not self.may else 0)
        self.condition(
            a + 64,
            '0fb60c28324aff8d40048848fc0fb64eff320a8d52048848fd0fb64afd320e8d76048848fe0fb64afe324efd8848ff4b',
            5,
            a + 64,
        )
        self.direct(a + 114, bytes.fromhex('8b5c241057578bcb'), 0)
        self.condition(
            a + 127,
            'f30f7e078b4c241c660fd683e80e0000f30f7e470883c11083c710ff4c2420660fd683f00e0000894c241c8d93e90e0000',
            5,
            a + 48,
            wide=True,
        )
        self.fixed(a + 182, '5f5e5d5b', a + 69, 0 if self.may else 3)
        verify(self.read(a + 186, 4) == bytes.fromhex('59c20c00'), a + 186)

    def transform(self):
        a = 0x1158F70 + self.offset
        self.function(a, 346)
        for off, args, hops in (
            (0, '81ec300600005356578bd9', (3, 0)),
            (55, '6a006a008d4c2414', (1, 0)),
            (68, '6a006a008d8c2434040000', (0, 1)),
            (84, '6a088d4c2410', (0, 0)),
            (95, '6a006a028d8c2424020000', (0, 0)),
            (111, '8d84241c020000508d4c2410', (0, 1)),
            (128, '6a088d4c2410', (0, 0)),
            (159, '0fb6c884c00f44cd0fb6c19952508d8c2428020000', (3, 0)),
            (185, '8d842420020000508d4c2414', (1, 0)),
            (202, '8d4c24106a08', (0, 0)),
            (228, '6a088d4c2410', (0, 0)),
            (239, '0fb6069952508d8c2424020000', (0, 2)),
            (257, '8d84241c020000508d4c2410', (1, 0)),
            (280, '8d84242c040000508d442410508bcb', (4, 0)),
            (300, '8bcb', (0, 0)),
            (307, '50ffb424480600008d8c2434040000', (1, 0)),
            (327, '8bcb', (0, 0)),
        ):
            self.direct(a + off, bytes.fromhex(args), hops[self.may])
        self.condition(a + 16, '8bbc2448060000befdffffff2bf703f083fe08', 13, a + 51)
        self.fixed(a + 37, '5f5e33c05b81c430060000c20c00')
        self.condition(a + 51, '85ff', 4, a + 37, stub=a + 5)
        self.condition(a + 139, '85f6', 14, a + 217, stub=a + 21)
        self.fixed(a + 143, '55bd01000000')
        raw, dest, sources = self.pieces(a + 149, 0)
        verify(raw[5:] == push(a + 159), a + 149)
        self.span(a + 149, raw[:5] + transfer(a + 154, dest), sources, [1])
        self.condition(a + 213, '4e', 5, a + 149, stub=a + 89)
        verify(self.read(a + 216, 1) == b'\x5d', a + 216)
        self.condition(a + 217, '85ff', 4, a + 280, stub=a + 100)
        self.fixed(a + 221, '8bb42440060000')
        self.condition(a + 274, '8d76014f', 5, a + 228)
        self.fixed(a + 334, '5f5e5b81c430060000c20c00', hops=2 if self.may else 0)

    def digest(self):
        a = 0x11598A0 + self.offset
        self.function(a, 352)
        loads = (4, 17, 31, 45, 66)
        block = self.target(a)
        raw, _, sources = self.pieces(a, 0)
        pool = struct.unpack_from('<I', raw, 4)[0]
        verify(
            all(b'\xa1' + word(pool + 4 * i) in raw for i in range(5))
            and push(a + 107) in raw
            and word(a + 131) + b'\x0f\x4c' in raw,
            block,
        )
        header = bytearray.fromhex(
            '83ec54a100000000350df0efbe890424a100000000350df0efbe89442404a100000000350df0efbe89442408'
            'a1000000005355350df0efbe568b74246489442418a100000000578b7c246c350df0efbe8bef89442420'
            '8d04fd0000000083e53f8bd98944246883ff407c18'
        )
        for i, index in enumerate(loads):
            header[index : index + 4] = word(pool + 4 * i)
        self.span(a, header, sources, loads)
        self.fixed(a + 107, 'c1ef068bff')
        self.direct(a + 112, bytes.fromhex('8d44241050568bcb'), 0)
        self.condition(a + 125, '83c6404f', 5, a + 112)
        self.direct(a + 131, bytes.fromhex('6a408d4424286a0050'), 2)
        self.direct(a + 145, bytes.fromhex('558d4424345650'), 3)
        self.condition(a + 157, '804c2c3c8083c41883fd38', 2, a + 204)
        self.direct(a + 170, bytes.fromhex('8d442410508d442428508bcb'), 3 if self.may else 0)
        self.direct(a + 187, bytes.fromhex('6a388d4424286a0050'), int(self.may))
        self.fixed(a + 201, '83c40c', a + 75)
        raw, dest, sources = self.pieces(a + 204, 16 if self.may else 14)
        verify(raw.endswith(push(a + 304)), a + 204)
        args = bytes.fromhex(
            '33d28bca81e100ff00008bc2c1e01003c8c1e1088bc2c1e8082500ff000003c8c1ea1803ca8b542468'
            '894c245c8bcac1e1108bc22500ff000003c88bc2c1e808c1e1082500ff000003c8c1ea188d44241003ca'
            '508d442428894c2464508bcb'
        )
        verify(len(args) == 95, a + 204)
        self.span(a + 204, args + transfer(a + 299, dest), sources)
        self.fixed(
            a + 304,
            '8b4c24708b44241089018b4424148941048b4424185f8941088b4424185e89410c8b4424185d8941105b83c454c20c00',
            hops=8 if self.may else 0,
        )

    def paired_loops(self):
        a = 0x89EC50 if self.may else 0x89E8B0
        self.function(a, 123)
        raw, dest, sources = self.pieces(a, 0 if self.may else 3)
        if self.may:
            verify(push(0x3416F1C) in raw and word(a + 118) in raw and self.target(0x3416F1C + 33) == a + 32, a)
            sources.append(0x3416F1C)
        else:
            verify(dest == a + 32 and self.target(sources[0] + 24, b'\x0f\x8c') == a + 118, a)
        self.span(a, bytes.fromhex('558b6c2410568bf183fd107c69538b5c2410578b7c2418c1ed048d9b00000000'), sources)
        for off, args in [(32, '8bce'), (39, '538d46045057ffb6140100008bce'), (58, '8bce'), (65, '8d8618010000505353')]:
            self.direct(a + off, bytes.fromhex(args), 0)
        raw, dest, sources = self.pieces(a + 79, 3 if self.may else 0)
        if self.may:
            verify(dest == a + 118, a + 79)
        else:
            verify(push(0x225E0AE) in raw and word(a + 32) in raw and self.target(0x225E0AE + 14) == a + 118, a + 79)
            sources.append(0x225E0AE)
        self.span(a + 79, raw[:35] + bytes.fromhex('75ac5f5b'), sources)
        self.fixed(a + 118, '5e5dc20c00', hops=int(self.may))
        a += 0x1D0
        self.function(a, 120)
        raw, dest, sources = self.pieces(a, 4 if self.may else 6)
        verify(dest == a + 38 and b'\x83\xfb\x10\x0f\x8c' in raw, a)
        self.span(
            a, bytes.fromhex('538b5c2410578bf983fb107c668b44241055568b7424142bc68daf1801000089442418c1eb04'), sources
        )
        self.direct(a + 38, bytes.fromhex('5503c65056'), 3 if self.may else 2)
        self.direct(a + 48, bytes.fromhex('83c40c8bcf'), 0)
        self.direct(a + 58, bytes.fromhex('568d47045056ffb7140100008bcf'), 0 if self.may else 4)
        self.direct(a + 77, bytes.fromhex('8bcf'), 0)
        raw, dest, sources = self.pieces(a + 84, 1 if self.may else 4)
        verify(dest == a + 115 and raw[27:29] == b'\x0f\x85', a + 84)
        self.span(a + 84, raw[:27] + bytes.fromhex('75b55e5d'), sources)
        self.fixed(a + 115, '5f5bc20c00')

    def related_entries(self):
        a = 0x1149180 + self.offset
        block = self.target(a)
        verify(self.read(block, 6) == bytes.fromhex('8b01ff7030c3'), block)
        self.function(a, 5)
        self.span(a, bytes.fromhex('8b01ff6030'), [block])
        a = 0x1159F60 + self.offset
        block = self.target(a)
        verify(self.read(block, 6) == push(a + 16) + b'\xc3', block)
        self.function(a, 5)
        self.span(a, transfer(a, a + 16, b'\xe9'), [block])
        a = 0x17AEF90 if self.may else 0x17ACCC0
        self.function(a, 19)
        self.condition(a, '8b4424048bc883e10f', 4, a + 16)
        self.fixed(a + 11, '2bc183c010')
        self.fixed(a + 16, 'c20400', a + 5)

    def import_groups(self):
        # Two groups of nine near-identical methods. Keep each method's own
        # IAT references, data addresses and callbacks. Only the first two
        # short bodies have extra branches into the preceding padding.
        start = 0x11DCD80 if self.may else 0x11DAAA0
        for i in range(18):
            if i < 9:
                a = start + 96 * i
                self.function(a, 82)
                moves = [(0, 6, []), (10, 8, []), (35, 5, []), (54, 6, [2]), (62, 5, [1]), (75, 6, [])]
                calls = (18, 25, 69)
                if i < 2:
                    self.short_links(a, i)
            else:
                a = start + 864 + 128 * (i - 9)
                self.function(a, 127)
                moves = [
                    (0, 6, []),
                    (6, 5, [1]),
                    (11, 7, []),
                    (29, 6, [2]),
                    (41, 8, []),
                    (66, 5, []),
                    (80, 6, [2]),
                    (99, 8, []),
                    (120, 6, []),
                ]
                calls = (49, 56, 107, 114)
            for off, length, fixups in moves:
                site = a + off
                raw, dest, sources = self.pieces(site, 0)
                verify(len(raw) == length and dest == site + length, site)
                self.span(site, raw, sources, fixups)
            for off in calls:
                site = a + off
                raw, _, sources = self.pieces(site, 0)
                verify(raw[:7] == push(site + 6) + b'\xff\x25', site)
                self.span(site, b'\xff\x15' + raw[7:], sources, [2])

    def short_links(self, a, i):
        for offset in [6, 33, 40] if i else [6, 31, 33, 40, 48, 51, 60, 67]:
            site = a + offset
            stub = site
            via = []
            while self.read(stub, 1) == b'\xeb':
                verify(len(via) < 4, stub)
                stub += 2 + struct.unpack('b', self.read(stub + 1, 1))[0]
                via.append(stub)
            raw, dest, sources = self.pieces(stub, 2 if self.may and offset == 60 else 0)
            if offset == 40:
                verify(raw == push(a + 48) + b'\xc3', site)
                body = b'\xeb\x06'
            elif offset in (33, 60):
                target = a + (62 if offset == 33 else 48)
                cc = int(offset == 60)
                if dest:
                    verify(dest == site + 2 and self.target(sources[-1], b'\x0f\x84') == target, site)
                else:
                    verify(push(site + 2) in raw and word(target) + bytes([15, 68 + cc]) in raw, site)
                body = struct.pack('<Bb', 116 + cc, target - site - 2)
            else:
                verify(dest == site + len(raw), site)
                body = raw
            self.span(site, body, via + sources)

    def related_callees(self):
        for march in (0x1932ED0, 0x1936B40):
            a = march + (0x30A0 if self.may else 0)
            self.function(a, 11)
            raw, _, sources = self.pieces(a, 0)
            verify(raw[:2] == b'\xc7\x05' and raw[10:] == bytes.fromhex('8d642404ff6424fc'), a)
            self.span(a, raw[:10] + b'\xc3', sources, [2, 6])

        a = 0x17AE100 if self.may else 0x17ABE30
        self.function(a, 23)
        self.direct(a, bytes.fromhex('568bf1'), 0 if self.may else 2, a + 32)
        self.direct(a + 8, b'\x8b\xce', 0, a + 80)
        raw, _, sources = self.pieces(a + 15, int(self.may))
        verify(raw == bytes.fromhex('56598b34248d642404') + push(a + 128) + b'\xc3', a + 15)
        self.span(a + 15, b'\x8b\xce\x5e' + transfer(a + 18, a + 128, b'\xe9'), sources)

        a = 0x89E170 if self.may else 0x89DDD0
        self.function(a, 114)
        self.fixed(
            a,
            '83ec088b4c240c8b442414538b5c24145556578beb8bf92bf82be88d7303897c24108d5101896c24142bd9bf04000000',
            hops=8,
        )
        self.condition(
            a + 48,
            '0fb60c2832088b6c24108d4004884c28fc0fb60c133248fd8b6c2414880a0fb648fe324eff8d5204884afd'
            '0fb648ff320e8d7604884afe4f',
            5,
            a + 48,
        )
        self.fixed(a + 106, '5f5e5d5b83c408c3', hops=3 if self.may else 4)

        a = 0x1158ED0 + self.offset
        self.function(a, 147)
        self.direct(a, bytes.fromhex('81ec300600008d04245657508bf1'), 3)
        self.direct(a + 19, b'\x8b\xc8', 0)
        self.condition(a + 26, '84c08d4424088bce50', 4, a + 72)
        self.direct(a + 37, b'', 0)
        self.direct(a + 42, bytes.fromhex('8d442408508d84241c020000508bce'), 0 if self.may else 3)
        raw, _, sources = self.pieces(a + 62, int(not self.may))
        verify(raw == bytes.fromhex('8d6424fc8904248d842430040000') + push(a + 105) + b'\xc3', a + 62)
        self.span(a + 62, bytes.fromhex('508d842430040000eb21'), sources)
        self.direct(a + 72, b'', 0)
        # May's call goes through a one-jump thunk in a masked gap. Keep
        # that address as a witness, and use its exact destination in IDA.
        thunk = 0x847E6A if self.may else a + 0x990
        self.direct(a + 77, bytes.fromhex('8d442408508d84242c040000508bce'), 2, thunk)
        if self.may:
            dest = self.target(thunk)
            verify(dest == a + 0x990, thunk)
            span = self.functions[-1]['spans'][-1]
            span['sources'].append(thunk)
            span['analysis'] = span['analysis'][:-10] + transfer(a + 92, dest).hex()
        self.fixed(a + 97, '508d842420020000')
        self.direct(a + 105, bytes.fromhex('ffb424440600008bce50'), 0)
        self.fixed(a + 120, '8bbc2440060000b9840000008bf0f3a55f5e81c430060000c20800', hops=3)

    def lookup_methods(self):
        tail_hops = (0, 0, 0, 1, 1, 0, 0, 0, 1) if self.may else (0, 1, 0, 1, 0, 1, 1, 0, 0)
        for i, hops in enumerate(tail_hops):
            a = 0x11DA7D0 + self.offset + 80 * i
            self.function(a, 72)
            self.condition(a, '8b4c24048b01813804000080', 5, a + 48)
            self.condition(a + 14, '8b5104f70210000100', 4, a + 48)
            self.fixed(a + 25, '8b8ab800000033c0')
            raw, _, sources = self.pieces(a + 53, hops)
            verify(
                raw[:3] == b'\x8b\x04\x85' and raw[7:] == bytes.fromhex('8982b800000083c8ff8d642408ff6424f8'), a + 53
            )
            table = struct.unpack_from('<I', raw, 3)[0] - 16
            self.condition(a + 33, '3b0c85' + word(table).hex(), 4, a + 53, fixups=[3])
            self.condition(a + 42, '4083f804', 2, a + 33)
            self.fixed(a + 48, '33c0c20400')
            self.span(a + 53, raw[:16] + b'\xc2\x04\x00', sources, [3])

    def long_loop(self):
        a = 0x17AD170 if self.may else 0x17AAEA0
        verify(self.read(a + 0x7CB, 10) == bytes.fromhex('5f5e5d5b83c408c21000'), a)
        self.function(a, 0x7D5)
        # Short links use storage in preceding methods. Read the original
        # bytes for every link even when that method has a projection too.
        loads = (
            0x155,
            0x15C,
            0x163,
            0x16A,
            0x176,
            0x182,
            0x18E,
            0x195,
            0x1A1,
            0x1AD,
            0x1B9,
            0x1C5,
            0x1D1,
            0x1DD,
            0x1E9,
            0x1F5,
        )
        sites = [
            0,
            3,
            14,
            18,
            21,
            27,
            31,
            35,
            41,
            43,
            46,
            48,
            54,
            57,
            60,
            66,
            69,
            71,
            77,
            80,
            88,
            92,
            96,
            102,
            104,
            109,
            118,
            129,
            138,
            146,
            183,
            0x2CD,
            0x2D5,
            0x50D,
            0x719,
        ]
        sites.extend(i + delta for delta in (0, 0x240) for i in loads)
        for off in sites:
            site = stub = a + off
            via = []
            while self.read(stub, 1) == b'\xeb':
                verify(len(via) < 12, stub)
                stub += 2 + struct.unpack('b', self.read(stub + 1, 1))[0]
                via.append(stub)
            raw, dest, sources = self.pieces(stub, 0)
            verify(dest == site + len(raw), site)
            if off == 18 and self.may:
                verify(raw == b'\x51\x5d', site)
                raw = b'\x8b\xe9'
            self.span(site, raw, via + sources)
        self.condition(a + 25, '', 5, a + 88, stub=a - 89)
        raw, _, sources = self.pieces(a + 83, 0)
        verify(raw == push(a + 0x2CD) + b'\xc3', a + 83)
        self.span(a + 83, transfer(a + 83, a + 0x2CD, b'\xe9'), sources)
        for off in (0xA8, 0xB2, 0x2E8, 0x2F2, 0x520, 0x52A, 0x72E, 0x738):
            self.direct(a + off, b'', 0, a + 0x1910)

    def joined(self, site, hops):
        """Normalize measured stack operations at instruction boundaries only."""
        raw, target, sources = self.pieces(site, hops[self.may])
        substitutions = {}
        for reg in (0, 1, 2, 3, 5, 6, 7):
            slot = 4 + reg * 8
            for encoded, opcode in (
                (f'8d6424fc89{slot:02x}24', 80),
                (f'89{slot + 64:02x}24fc8d6424fc', 80),
                (f'8d6424048b{slot + 64:02x}24fc', 88),
                (f'8b{slot:02x}248d642404', 88),
            ):
                substitutions[bytes.fromhex(encoded)] = bytes([opcode + reg])
            for dest in (0, 1, 2, 3, 5, 6, 7):
                substitutions[bytes([80 + reg, 88 + dest])] = bytes([139, 192 + 8 * dest + reg])
        for size in (12, 16):
            substitutions[bytes([141, 100, 36, size + 4, 255, 100, 36, 252 - size])] = bytes([194, size, 0])
        instructions = list(ix.Decoder(32, raw))
        verify(not any(i.is_invalid for i in instructions), site)
        out = bytearray()
        k = 0
        while k < len(instructions):
            first = instructions[k]
            if k + 1 < len(instructions):
                pair = raw[first.ip : instructions[k + 1].next_ip]
                if pair in substitutions:
                    out.extend(substitutions[pair])
                    k += 2
                    continue
            out.extend(raw[first.ip : first.next_ip])
            k += 1
        return bytes(out), target, sources

    def round_helpers(self):
        a = 0x17AD0D0 if self.may else 0x17AAE00
        self.function(a, 145)
        self.condition(a, '51568b7424108bce83e11f894c2404', 4, a + 107)
        for offset, size, hops in ((17, 90, (18, 0)), (107, 38, (0, 5))):
            body, dest, sources = self.joined(a + offset, hops)
            verify(dest is None and len(body) == size and body.endswith(b'\xc2\x0c\x00'), a + offset)
            self.span(a + offset, body, sources)

        # All three methods have the same eight table reads. Different
        # builds split them at different instruction boundaries.
        table = 0x1F24C68 if self.may else 0x1F1EC68
        for i, hops in enumerate(((63, 0), (0, 0), (61, 0))):
            entry = a + 0x19B0 + 0x1B0 * i
            body, dest, sources = self.joined(entry, hops)
            verify(dest is None and len(body) == 426 and body.endswith(b'\xc2\x0c\x00'), entry)
            fixups = [ins.next_ip - 4 for ins in ix.Decoder(32, body) if ins.memory_displacement == table]
            verify(len(fixups) == 8 and all(body[k : k + 4] == word(table) for k in fixups), entry)
            self.function(entry, len(body))
            self.span(entry, body, sources, fixups)

    def table_setup(self):
        a = 0x17ADA10 if self.may else 0x17AB740
        self.function(a, 0x6B3)
        self.condition(a, '81ec9000000053568bb4249c000000578bd981fe80000000', 5, a + 0x4A)
        self.condition(a + 0x4A, '81fec0000000', 5, a + 0xCB)
        self.condition(a + 0xCB, '81fe00010000', 5, a + 0xE9)
        for off, end in [(0x1A, 0x4A), (0x52, 0xCB)]:
            body, _, sources = self.pieces(a + off, 0)
            verify(body[-6:] == push(a + 0xE9) + b'\xc3', a + off)
            branch = transfer(a + end - 5, a + 0xE9, b'\xe9') if off == 0x1A else b'\xeb\x1e'
            verify(len(body) - 6 + len(branch) == end - off, a + off)
            self.span(a + off, body[:-6] + branch, sources)
        self.direct(a + 0xD3, bytes.fromhex('6a20ffb424a80000008d44241450'), 1 if self.may else 2)
        self.fixed(a + 0xE6, '83c40c', a + 0x68)
        # Setup calls embed absolute addresses for constants or indexed tables.
        for off, end, target, fixups in (
            (0xE9, 0x12F, a + 0x1220, [56]),
            (0x12F, 0x145, a + 0x1220, [6]),
            (0x145, 0x17B, a + 0x1220, [38]),
            (0x17B, 0x191, a + 0x1220, [6]),
            (0x2E1, 0x304, a - 0x940, [10, 16]),
            (0x304, 0x327, a - 0x940, [10, 16]),
            (0x3F1, 0x437, a + 0x1220, [56]),
            (0x437, 0x44D, a + 0x1220, [6]),
            (0x5A0, 0x5C3, a - 0x940, [10, 16]),
            (0x5C3, 0x5E6, a - 0x940, [10, 16]),
        ):
            for count in range(12):
                raw, dest, sources = self.joined(a + off, (count, count))
                if dest == target:
                    break
            verify(dest == target and raw[-5:] == push(a + end) and len(raw) == end - off, a + off)
            for k in fixups:
                verify(0x1E80000 < struct.unpack_from('<I', raw, k)[0] < 0x1E90000, a + off + k)
            self.span(a + off, raw[:-5] + transfer(a + end - 5, target), sources, fixups)
        for off, size, cc, taken, hops in (
            (0x191, 318, 5, 0x3F1, (32, 0)),
            (0x327, 184, 12, 0x2E1, (14, 0)),
            (0x5E6, 187, 12, 0x5A0, (0, 0)),
        ):
            raw, _, _ = self.pieces(a + off, hops[self.may])
            self.condition(a + off, raw[:size].hex(), cc, a + taken, wide=True)
        self.fixed(a + 0x2D5, '8bb424a800000083c60233ff')
        body, dest, sources = self.joined(a + 0x44D, (41, 35))
        verify(dest == a + 0x5A0 and len(body) == 339, a + 0x44D)
        self.span(a + 0x44D, body, sources)
        for off, hops in [(0x3E5, (0, 0)), (0x6A7, (2, 2))]:
            body, dest, sources = self.joined(a + off, hops)
            verify(dest is None and body == bytes.fromhex('5f5e5b81c490000000c20c00'), a + off)
            self.span(a + off, body, sources)

    def forward_loop(self):
        a = 0x17AE1B0 if self.may else 0x17ABEE0
        self.function(a, 0x80A)
        for off, end, hops in [
            (0, 0x47, (12, 0)),
            (0x67, 0x248, (71, 64)),
            (0x268, 0x480, (0, 61)),
            (0x542, 0x756, (61, 71)),
        ]:
            body, dest, sources = self.joined(a + off, hops)
            verify(dest == a + end and len(body) == end - off, a + off)
            self.span(a + off, body, sources)
        for off, code, hops in [
            (0x47, '538d47f850568bcd', (4, 0)),
            (0x54, '5657538bcd', (0, 2)),
            (0x248, '578d45f850568bcb', (0, 4)),
            (0x255, '5655578bcb', (3, 3)),
            (0x480, '538d45f850568bcf', (0, 5)),
            (0x48D, '5655538bcf', (2, 0)),
            (0x756, '538d47f850568bcd', (3, 3)),
            (0x763, '5657538bcd', (2, 0)),
        ]:
            self.direct(a + off, bytes.fromhex(code), hops[self.may], a + 0xC30)
        for off, reg in [(0x5E, 'c7'), (0x25F, 'c5'), (0x497, 'c5'), (0x76D, 'c7')]:
            self.condition(a + off, '83' + reg + '10ff4c2424', 5, a + off - 23)
        self.condition(a + 0x4A0, '817c242080000000', 5, a + 0x542, wide=True)
        for off, hops in [(0x4AE, (0, 19)), (0x776, (22, 0))]:
            body, dest, sources = self.joined(a + off, hops)
            verify(dest is None and len(body) == 148 and body.endswith(b'\xc2\x10\x00'), a + off)
            self.span(a + off, body, sources)
