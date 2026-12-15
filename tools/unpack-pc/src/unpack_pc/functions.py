"""Static IDA reconstructions for the two verified 2.3 images only.

Addresses below refer to the unmodified executable at its preferred base.
Each row records the displaced bytes, witnesses, and new fixup locations.
Do not apply these projections to a playable executable.
"""

import re
import struct

import iced_x86 as ix

from .objects import ObjectViews

BASE = 0x400000
RETURN = bytes.fromhex('8d642404ff6424fc')
# Complete analysis files, including all transferred HIGHLOW relocations.
VIEW_SHA256 = {
    '02030004': 'd601e75f6132fa66055359f531ce0529a9043e56a7931567d8f5db0b539bde2a',
    '02030010': '83630ea5bf2cb27f1369ec72226609b3e77e340a986f5c9c2ad7641498b72c72',
}


def require(ok, site):
    if not ok:
        raise ValueError(f'unexpected DDON function layout at {site:#x}')


class Views(ObjectViews):
    def __init__(self, source, resource):
        self.source = source
        self.may = {'02030004': False, '02030010': True}[resource]
        self.functions = []

    def read(self, site, length):
        return self.source[site - BASE : site - BASE + length]

    def target(self, site, opcode=b'\xe9'):
        require(self.read(site, len(opcode)) == opcode, site)
        end = site + len(opcode) + 4
        return end + struct.unpack('<i', self.read(end - 4, 4))[0]

    def function(self, entry, length):
        self.functions.append({'entry': entry, 'end': entry + length, 'spans': []})

    def span(self, site, body, sources, fixups=()):
        row = self.functions[-1]
        require(row['entry'] <= site < site + len(body) <= row['end'], site)
        row['spans'].append(
            {
                'va': site,
                'sources': sources,
                'fixups': [site + k for k in fixups],
                'original': self.read(site, len(body)).hex(),
                'analysis': body.hex(),
            }
        )

    def callbacks(self):
        # Twenty adjacent eight-transfer callbacks. Each has one displaced
        # call. The other build has that exact slot intact, and a different
        # displaced slot. Recover the callee from the unique local CALL/JMP
        # pair returning to the next instruction, never from a build delta.
        start = 0x53B9F0 if self.may else 0x53B7A0
        offset = 20 if self.may else 25
        called = 0x1140600 if self.may else 0x113E300
        witnesses = {}
        for match in re.finditer(rb'(?=\xe8....\xe9....)', self.source, re.DOTALL):
            pc = BASE + match.start()
            dest = self.target(pc + 5)
            if start <= dest < start + 20 * 48 and self.target(pc, b'\xe8') == called:
                witnesses.setdefault(dest, []).append(pc)
        for entry in range(start, start + 20 * 48, 48):
            site = entry + offset
            require(self.read(site, 1) == b'\xe9' and len(witnesses.get(site + 5, [])) == 1, site)
            require(
                all(self.read(entry + i, 1) == (b'\xe9' if i in (offset, 35) else b'\xe8') for i in range(0, 40, 5)),
                entry,
            )
            self.function(entry, 40)
            self.span(site, b'\xe8' + struct.pack('<i', called - site - 5), witnesses[site + 5])
        self.callback_chains(offset, called)

    def release(self):
        # March skips the last of three adjacent object release tests.
        # May's corresponding instructions are already intact.
        if self.may:
            return
        site, pair = 0x9BD286, 0x4DDF65
        head = self.target(site)
        require(self.target(pair, b'\x0f\x84') == site + 25 and self.target(pair + 6) == site + 10, pair)
        self.function(0x9BD220, 0x9F)
        self.span(site, self.read(head, 8) + b'\x74\x0f', [head, pair])

    def accessors(self):
        entry = 0x9B25A0 if self.may else 0x9B0B10
        block = self.target(entry)
        tail = self.target(block + 8, b'\x0f\x85')
        require(self.target(block + 14) == entry + 14 and self.read(entry + 14, 1) == b'\xc3', block)
        self.function(entry, 15)
        self.span(entry, self.read(block, 10) + struct.pack('<i', tail - entry - 14), [block], [2])
        # The conditional tail call enters another displaced function. Both
        # builds load the same two context fields, then compare the high
        # words before the intact low-word comparison at tail+0x24.
        require(tail == (0xA2B4F0 if self.may else 0xA29970), tail)
        first = 0x335B369 if self.may else 0x23DA708
        second = first + 6 if self.may else 0x34AD43A
        last = 0x3F9E08F if self.may else second + 6
        loads = self.read(first, 6) + self.read(second, 6)
        require(
            loads == bytes.fromhex('8b811c2904008b9110290400')
            and self.target(last + 22, b'\x0f\x87') == tail + 0x6D
            and self.target(last + 28) == tail + 0x24
            and self.read(tail + 0x6D, 3) == b'\x5f\x5e\xc3',
            tail,
        )
        self.function(tail, 0x70)
        self.span(tail, loads + self.read(last, 22) + b'\x77\x49', [first, second, last])
        for march, size in [(0x1148950, 5), (0x11489B0, 6), (0x1148A00, 6)]:
            entry = march + (0x22E0 if self.may else 0)
            block = self.target(entry)
            require(self.read(block + size, 8) == RETURN, block)
            self.function(entry, size + 1)
            self.span(entry, self.read(block, size) + b'\xc3', [block], [1] if size == 5 else [])

    def destructor(self):
        # The adjacent deleting destructor has the same type and allocator.
        # The three original fragments independently name both addresses,
        # the two branches, the virtual slot and callee stack adjustment.
        entry = 0x114A760 if self.may else 0x1148480
        first, middle, last = (self.target(entry + n) for n in (0, 16, 28))
        twin = entry + 48
        body = self.read(twin, 34)
        call = 0x49AFB9 if self.may else 0x784DDC
        require(
            self.read(first, 5) == body[:5]
            and self.read(first + 13, 8) == body[6:14]
            and self.read(middle, 6) == body[16:22]
            and self.read(call, 3) == b'\xff\x60\x34'
            and self.read(0x2D2552A if self.may else call - 5, 5) == b'\x68' + struct.pack('<I', entry + 28)
            and self.read(last, 17) == bytes.fromhex('56588b34248d6424048d642408ff6424f8'),
            entry,
        )
        self.function(entry, 34)
        self.span(entry, body, [first, middle, 0x2D25520 if self.may else 0x784DD2, call, last, twin], [10, 18])

    def predicates(self):
        # The false branch is itself a short jump back into a displaced
        # block. Put the original XOR and RET at that branch, including one
        # byte of verified padding. The virtual call keeps its original slot.
        for march, flag, slot in [(0x1148AB0, 1, 0x14), (0x1148B70, 0, 0x1C), (0x1148C10, 2, 0x18)]:
            entry = march + (0x22E0 if self.may else 0)
            check = entry + (6 if flag else 0)
            fail = check + 24
            block, zero, call = (self.target(check + n) for n in (0, 5, 10))
            self.function(entry, fail + 3 - entry)
            if flag:
                first = self.target(entry)
                require(self.read(first, 4) == bytes([0xF6, 0x41, 4, flag]), first)
                if flag == 1 or self.may:
                    require(self.target(first + 4, b'\x0f\x84') == fail and self.target(first + 10) == check, first)
                else:
                    self.check_select(first + 4, check, fail)
                self.span(entry, self.read(first, 4) + b'\x74\x18', [first])
            require(
                self.read(block, 8) == bytes.fromhex('8b89f00e000085c9')
                and self.read(call, 5) == bytes([0x8B, 1, 0x8B, 0x40, slot])
                and self.read(call + 5, 7) == b'\x68' + struct.pack('<I', check + 17) + b'\xff\xe0'
                and self.read(fail, 2) == b'\xeb\xeb'
                and self.read(fail + 2, 1) in (b'\x90', b'\xcc')
                and self.read(zero, 10) == b'\x32\xc0' + RETURN,
                entry,
            )
            sources = [block]
            if self.may and flag == 2:
                sources.extend([0x292B46A, 0x2D28A3B, 0xD987E9])
                require(
                    self.target(block + 13) == 0x292B46A
                    and self.target(0x292B470) == 0x2D28A3B
                    and self.read(0x2D28A3B, 8) == b'\xba' + struct.pack('<I', fail) + b'\x0f\x44\xca'
                    and self.target(0x2D28A48) == 0xD987E9,
                    block,
                )
            elif not self.may and flag == 1:
                self.check_select(block + 8, check + 10, fail)
            else:
                require(self.target(block + 8, b'\x0f\x84') == fail and self.target(block + 14) == check + 10, block)
            self.span(check, self.read(block, 8) + b'\x74\x0e', sources)
            self.span(check + 10, self.read(call, 5) + b'\xff\xd0', [call])
            self.span(fail, self.read(zero, 2) + b'\xc3', [zero])

    def check_select(self, site, resume, fail):
        require(
            self.read(site, 26)
            == b'\x68'
            + struct.pack('<I', resume)
            + bytes.fromhex('50518b442408b9')
            + struct.pack('<I', fail)
            + bytes.fromhex('0f44c1894424085958c3'),
            site,
        )

    def buffer(self):
        # The same 34 displaced sites occur in both versions. All but one
        # contain a single memory operation or a direct call with an explicit
        # continuation. The loop bound uses JB in May and CMOVB in March.
        entry = 0x114B150 if self.may else 0x1148E70
        self.function(entry, 0x163)
        sites = (
            0x14,
            0x1D,
            0x26,
            0x30,
            0x39,
            0x3F,
            0x45,
            0x51,
            0x5D,
            0x62,
            0x6D,
            0x89,
            0x8F,
            0x9C,
            0xB0,
            0xB6,
            0xBC,
            0xC2,
            0xCF,
            0xD4,
            0xDA,
            0xE0,
            0xE6,
            0xF4,
            0xFF,
            0x10B,
            0x110,
            0x116,
            0x11C,
            0x135,
            0x13B,
            0x142,
            0x14D,
            0x155,
        )
        for offset in sites:
            site = entry + offset
            block = self.target(site)
            if offset == 0x9C:
                sources = [block]
                if self.may:
                    require(
                        self.target(block, b'\x0f\x82') == entry + 0x131 and self.target(block + 6) == site + 6, block
                    )
                else:
                    sources.extend([0x28BA9CF, 0xB116B2, 0x49B90A])
                    require(
                        self.read(block, 5) == b'\x68' + struct.pack('<I', site + 6)
                        and self.read(0x28BA9D5, 4) == struct.pack('<I', entry + 0x131)
                        and self.read(0xB116B2, 3) == b'\x0f\x42\xca',
                        block,
                    )
                self.span(site, b'\x0f\x82' + struct.pack('<i', entry + 0x131 - site - 6), sources)
            elif offset in (0x5D, 0xCF, 0x10B, 0x14D):
                require(self.read(block, 5) == b'\x68' + struct.pack('<I', site + 5), block)
                dest = self.target(block + 5)
                self.span(site, b'\xe8' + struct.pack('<i', dest - site - 5), [block])
            else:
                i = ix.Decoder(32, self.read(block, 15), ip=block).decode()
                require(
                    i.flow_control == ix.FlowControl.NEXT
                    and i.len in (6, 7)
                    and self.target(i.next_ip) == site + i.len,
                    site,
                )
                self.span(site, self.read(block, i.len), [block], [2] if offset == 0x26 else [])

    def pieces(self, site, hops):
        """Join only the measured number of direct branches at a listed site."""
        address = self.target(site)
        sources = []
        body = bytearray()
        for _ in range(hops + 1):
            sources.append(address)
            for i in ix.Decoder(32, self.read(address, 1024), ip=address):
                if i.flow_control == ix.FlowControl.UNCONDITIONAL_BRANCH:
                    address = self.target(i.ip)
                    break
                body.extend(self.read(i.ip, i.len))
                if i.flow_control in (ix.FlowControl.INDIRECT_BRANCH, ix.FlowControl.RETURN):
                    require(len(sources) == hops + 1, site)
                    return bytes(body), None, sources
            else:
                raise ValueError(f'missing terminator at {address:#x}')
        return bytes(body), address, sources

    def direct(self, site, setup, hops, expected=None):
        # A pushed continuation followed by a direct jump. Retain the actual
        # target even when it lies outside the view. A nearby copy thunk
        # alone does not establish that the call goes through that thunk.
        raw, dest, sources = self.pieces(site, hops)
        end = site + len(setup) + 5
        require(dest is not None and raw[-5:] == b'\x68' + struct.pack('<I', end), site)
        prefix = raw[:-5]
        for reg in (0, 1, 2, 3, 5, 6, 7):
            mod = bytes([0x04 + reg * 8])
            push = bytes([0x50 + reg])
            prefix = prefix.replace(b'\x8d\x64\x24\xfc\x89' + mod + b'\x24', push)
            prefix = prefix.replace(b'\x89' + bytes([0x44 + reg * 8]) + b'\x24\xfc\x8d\x64\x24\xfc', push)
        if prefix != setup:
            # Alternate MOV encodings in the paired object methods.
            for encoded, mov in [
                ('515f', '8bf9'),
                ('5759', '8bcf'),
                ('515e', '8bf1'),
                ('515b', '8bd9'),
                ('5359', '8bcb'),
                ('5659', '8bce'),
                ('5059', '8bc8'),
                ('5559', '8bcd'),
            ]:
                prefix = prefix.replace(bytes.fromhex(encoded), bytes.fromhex(mov))
        require(prefix == setup and (expected is None or dest == expected), site)
        self.span(site, setup + b'\xe8' + struct.pack('<i', dest - end), sources)

    def field_wrappers(self):
        # Entry, paired entry, arguments and number of intermediate jumps
        # before the pushed continuation, separately measured in each image.
        for march, may, args, hops in (
            (0x53DEB0, 0x53E100, '516a04518d44240850', (3, 3)),
            (0x53DEE0, 0x53E130, '518d41046a04508d44240850', (2, 0)),
            (0x53DF10, 0x53E160, '68280100008d410850ff74240c', (3, 2)),
            (0x11590D0, 0x115B3B0, '6a108d81d80e000050ff74240c', (1, 0)),
            (0x11594F0, 0x115B7D0, '518d41406a04508d44240850', (0, 3)),
            (0x1159A00, 0x115BCE0, '6a388d410850ff74240c', (1, 0)),
            (0x115A0F0, 0x115C3D0, '6810020000ff7424088d81980a000050', (1, 0)),
            (0x115A120, 0x115C400, '6810020000ff7424088d414450', (2, 1)),
            (0x115A150, 0x115C430, '6810020000ff7424088d81a80c000050', (0, 0)),
            (0x115A180, 0x115C460, '6810020000ff7424088d815402000050', (3, 1)),
            (0x115A1B0, 0x115C490, '6810020000ff7424088d816404000050', (0, 0)),
            (0x115A1E0, 0x115C4C0, '6810020000ff7424088d817406000050', (0, 1)),
            (0x115A210, 0x115C4F0, '6810020000ff7424088d818408000050', (0, 0)),
            (0x53E630, 0x53E880, '6a048d4424085051', (0, 3)),
            (0x53E660, 0x53E8B0, '6a048d442408508d410450', (1, 3)),
            (0x53E690, 0x53E8E0, '6828010000ff7424088d410850', (1, 1)),
            (0x720220, 0x720480, '518d81940a00006a04508d44240850', (2, 0)),
            (0x1159F70, 0x115C250, '6a10ff7424088d81d80e000050', (0, 1)),
            (0x1159FA0, 0x115C280, '6a04ff7424088d81940a000050', (1, 0)),
            (0x1159FD0, 0x115C2B0, '6a048d442408508d414050', (2, 0)),
            (0x115A240, 0x115C520, '6a38ff7424088d410850', (2, 0)),
        ):
            entry = may if self.may else march
            setup = bytes.fromhex(args)
            site = entry + len(setup) + 5
            tail = self.target(site)
            if march in (0x53DEB0, 0x53DEE0, 0x720220, 0x11594F0):
                require(self.read(tail, 15) == bytes.fromhex('8b44240c83c410') + RETURN, tail)
                end = self.read(tail, 7) + b'\xc3'
            elif march == 0x53DF10:
                require(self.read(tail, 15) == bytes.fromhex('8b44241083c40c8d642408ff6424f8'), tail)
                end = self.read(tail, 7) + b'\xc2\x04\x00'
            else:
                require(self.read(tail, 11) == bytes.fromhex('83c40c8d642408ff6424f8'), tail)
                end = b'\x83\xc4\x0c\xc2\x04\x00'
            self.function(entry, site - entry + len(end))
            self.direct(entry, setup, hops[self.may])
            self.span(site, end, [tail])

    def string_length(self):
        a = 0x115C2E0 if self.may else 0x115A000
        self.function(a, 39)
        self.direct(a, bytes.fromhex('568b74240857568bf9'), 2 if self.may else 0, a + 0x240)
        # The LEA lives inside the preceding wrapper's displaced area.
        lea = self.target(a - 0x5B)
        require(
            self.read(a + 14, 2) == b'\xeb\x95'
            and self.read(lea, 3) == b'\x8d\x4e\x01'
            and self.target(lea + 3) == a + 17,
            lea,
        )
        loop = self.target(a + 17)
        require(
            self.read(loop, 5) == bytes.fromhex('8a064684c0')
            and self.target(loop + 5, b'\x0f\x85') == a + 17
            and self.target(loop + 11) == a + 24,
            loop,
        )
        self.span(a + 14, self.read(lea, 3) + self.read(loop, 5) + b'\x75\xf9', [a - 0x5B, lea, loop])
        self.direct(a + 24, bytes.fromhex('2bf1568bcf'), int(self.may), a - 0x30)
        raw, _, sources = self.pieces(a + 34, 0)
        pop = '8b3c248d642404' if self.may else '8d6424048b7c24fc'
        require(raw == bytes.fromhex(pop + '8d6424048b7424fc8d642408ff6424f8'), a + 34)
        self.span(a + 34, bytes.fromhex('5f5ec20400'), sources)

    def factory(self):
        a = 0x114AFB0 if self.may else 0x1148CD0
        self.function(a, 62)
        raw, dest, sources = self.pieces(a, 0 if self.may else 1)
        require(
            dest == self.target(a + 0x45, b'\xe8')
            and raw[-10] == 0x68
            and raw[-5:] == b'\x68' + struct.pack('<I', a + 11),
            a,
        )
        self.span(a, b'\x56' + raw[-10:-5] + b'\xe8' + struct.pack('<i', dest - a - 11), sources, [2])
        raw, _, sources = self.pieces(a + 11, 0)
        require(
            raw[:9] == self.read(a + 0x4A, 9)
            and raw[13:20] == bytes.fromhex('6a1068080f0000')
            and raw[20:] == b'\x68' + struct.pack('<I', a + 34) + b'\xff\x62\x20',
            a + 11,
        )
        self.span(a + 11, raw[:20] + b'\xff\x52\x20', sources, [9])
        test = self.target(a + 34)
        require(self.target(test + 4, b'\x0f\x84') == a + 58 and self.target(test + 10) == a + 40, test)
        self.span(a + 34, bytes.fromhex('8bf085f67412'), [test])
        raw, dest, sources = self.pieces(a + 40, 0)
        require(raw[:5] == bytes.fromhex('8d4e08c706') and raw[9:] == b'\x68' + struct.pack('<I', a + 54), a + 40)
        self.span(a + 40, raw[:9] + b'\xe8' + struct.pack('<i', dest - a - 54), sources, [5])
        for offset, stub, result in [(54, 16, b'\x8b\xc6'), (58, 5, b'\x33\xc0')]:
            require(self.read(a + offset, 2) == struct.pack('<Bb', 0xEB, stub - offset - 2), a + offset)
            raw, _, sources = self.pieces(a + stub, int(self.may or stub == 5))
            require(
                raw[:2] == result
                and raw[2:-8] in (bytes.fromhex('8b34248d642404'), bytes.fromhex('8d6424048b7424fc'))
                and raw[-8:] == RETURN,
                a + stub,
            )
            self.span(a + offset, result + b'\x5e\xc3', [a + stub] + sources)

    def clear_buffer(self):
        a = 0x114A8D0 if self.may else 0x11485F0
        self.function(a, 92)
        for offset, prefix, taken in [(0, '568bf183bef00e000000', 28), (28, '8b96fc0e000085d2', 60)]:
            site = a + offset
            setup = bytes.fromhex(prefix)
            block = self.target(site)
            end = site + len(setup) + 2
            raw, dest, sources = self.pieces(site, 0)
            if dest is not None:
                require(dest == end and self.target(block + len(raw) - 6, b'\x0f\x84') == a + taken, site)
            else:
                require(
                    b'\x68' + struct.pack('<I', end) in raw
                    and struct.pack('<I', a + taken) + b'\x0f\x44' in raw
                    and raw.endswith(b'\xc3'),
                    site,
                )
            self.span(site, setup + bytes([0x74, a + taken - end]), sources)
        for offset, length, slot in [(12, 5, 0x2C), (17, 11, 0x28), (38, 12, 0x34)]:
            site = a + offset
            raw, _, sources = self.pieces(site, int(offset == 38 and not self.may))
            require(raw[-8:] == b'\x68' + struct.pack('<I', site + length) + bytes([0xFF, 0x60, slot]), site)
            args = raw[:-8].replace(bytes.fromhex('8d6424fc891424'), b'\x52')
            require(len(args) + 3 == length, site)
            self.span(site, args + bytes([0xFF, 0x50, slot]), sources, [2] if offset == 38 else [])
        raw, dest, sources = self.pieces(a + 50, 0)
        require(len(raw) == 10 and dest == a + 60, a + 50)
        self.span(a + 50, raw, sources)
        raw, _, sources = self.pieces(a + 60, 2 if self.may else 0)
        require(raw[30:] == bytes.fromhex('8d6424048b7424fc') + RETURN, a + 60)
        self.span(a + 60, raw[:30] + b'\x5e\xc3', sources)


def collect(source, resource):
    views = Views(source, resource)
    views.callbacks()
    views.release()
    views.accessors()
    views.destructor()
    views.predicates()
    views.buffer()
    views.field_wrappers()
    views.string_length()
    views.factory()
    views.clear_buffer()
    views.objects()
    return sorted(views.functions, key=lambda row: row['entry'])


def apply_views(data, rows, blocks, removed):
    for row in rows:
        for edit in row['spans']:
            start = edit['va'] - BASE
            patch = bytes.fromhex(edit['analysis'])
            stop = start + len(patch)
            require(data[start:stop].hex() == edit['original'] and removed.isdisjoint(range(start, stop)), edit['va'])
            # Old operands can be embedded inside overwritten fragments.
            # A stale HIGHLOW here would rebase unrelated instructions.
            for page in range((start - 3) & ~4095, stop, 4096):
                blocks[page] = [r for r in blocks[page] if r + 4 <= start or r >= stop]
            for va in edit['fixups']:
                rva = va - BASE
                require(start <= rva <= stop - 4, va)
                blocks[rva & ~4095].append(rva)
            data[start:stop] = patch
