"""Evidence from the actual PE bytes, independent of IDA's item boundaries."""

import hashlib
import re
import struct
import uuid

import pefile

from .tables import escaped, metadata, table


def digest(data):
    return hashlib.sha256(data).hexdigest()


def text(value):
    return value.decode('utf-8', 'backslashreplace') if isinstance(value, bytes) else str(value)


def headers(pe, data, out):
    base = pe.OPTIONAL_HEADER.ImageBase
    with table(out, 'sections.tsv', 'index name rva va virtual_size file_offset file_size flags sha256') as write:
        for i, s in enumerate(pe.sections):
            name = escaped(text(s.Name.rstrip(b'\0')))
            start, size = s.PointerToRawData, s.SizeOfRawData
            payload = data[start : start + size]
            if len(payload) != size:
                raise ValueError(f'truncated section {i}')
            write(
                f'{i}\t{name}\t{s.VirtualAddress:#x}\t{base + s.VirtualAddress:#x}\t{s.Misc_VirtualSize}\t{start:#x}\t{size}\t{s.Characteristics:#x}\t{digest(payload)}\n'
            )
    directories = {}
    for i, d in enumerate(pe.OPTIONAL_HEADER.DATA_DIRECTORY):
        record = {'size': d.Size}
        if d.Size:
            # The security directory alone uses a file offset.
            off = d.VirtualAddress if i == 4 else pe.get_offset_from_rva(d.VirtualAddress)
            if i != 4:
                record['rva'] = hex(d.VirtualAddress)
            record.update(file_offset=hex(off), sha256=digest(data[off : off + d.Size]))
        directories[d.name] = record

    def fields(header):
        return {k: v['Value'] for k, v in header.dump_dict().items() if isinstance(v, dict)}

    metadata(
        out / 'headers.json',
        dict(
            dos=fields(pe.DOS_HEADER),
            coff=fields(pe.FILE_HEADER),
            optional=fields(pe.OPTIONAL_HEADER),
            directories=directories,
            warnings=pe.get_warnings(),
        ),
    )
    debug = []
    for entry in pe.DIRECTORY_ENTRY_DEBUG:
        d = entry.struct
        raw = pe.get_data(d.AddressOfRawData, d.SizeOfData)
        info = dict(
            type=d.Type,
            rva=hex(d.AddressOfRawData),
            size=d.SizeOfData,
            sha256=digest(raw),
            recorded_offset=hex(d.PointerToRawData),
            mapped_offset=hex(pe.get_offset_from_rva(d.AddressOfRawData)),
            same_payload=raw == data[d.PointerToRawData : d.PointerToRawData + d.SizeOfData],
        )
        if raw.startswith(b'RSDS'):
            info.update(
                guid=str(uuid.UUID(bytes_le=raw[4:20])),
                age=int.from_bytes(raw[20:24], 'little'),
                pdb=text(raw[24:].rstrip(b'\0')),
            )
        debug.append(info)
    metadata(out / 'debug.json', debug)


def resources(pe, out):
    def label(node):
        return escaped(node.name if node.name is not None else node.id)

    with table(out, 'resources.tsv', 'type name language codepage rva file_offset size sha256') as write:
        for kind in pe.DIRECTORY_ENTRY_RESOURCE.entries:
            for item in kind.directory.entries:
                for lang in item.directory.entries:
                    d = lang.data.struct
                    rva = d.OffsetToData
                    raw = pe.get_data(rva, d.Size)
                    if len(raw) != d.Size:
                        raise ValueError('truncated PE resource')
                    write(
                        f'{label(kind)}\t{label(item)}\t{label(lang)}\t{d.CodePage}\t{rva:#x}\t{pe.get_offset_from_rva(rva):#x}\t{d.Size}\t{digest(raw)}\n'
                    )
                    if kind.id == 24:
                        (out / f'manifest-{item.id}-{lang.id}.xml').write_bytes(raw)
    metadata(
        out / 'version.json',
        [
            {text(k): text(v) for k, v in tab.entries.items()}
            for group in pe.FileInfo
            for block in group
            for tab in getattr(block, 'StringTable', [])
        ],
    )


def linkage(pe, out):
    with table(out, 'imports.tsv', 'descriptor dll first_thunk_rva slot_va ordinal name') as write:
        for i, desc in enumerate(pe.DIRECTORY_ENTRY_IMPORT):
            for slot in desc.imports:
                write(
                    f'{i}\t{text(desc.dll)}\t{desc.struct.FirstThunk:#x}\t{slot.address:#x}\t{slot.ordinal if slot.ordinal is not None else ""}\t{text(slot.name or b"")}\n'
                )
    with table(out, 'exports.tsv', 'ordinal rva name forwarder') as write:
        if hasattr(pe, 'DIRECTORY_ENTRY_EXPORT'):
            for s in pe.DIRECTORY_ENTRY_EXPORT.symbols:
                write(f'{s.ordinal}\t{s.address:#x}\t{text(s.name or b"")}\t{text(s.forwarder or b"")}\n')


def relocations(pe, out):
    # pefile materializes hundreds of thousands of objects and may stop a
    # block on duplicate slots. Stream the measured PE32 HIGHLOW blocks.
    d = pe.OPTIONAL_HEADER.DATA_DIRECTORY[5]
    base = pe.OPTIONAL_HEADER.ImageBase
    raw = pe.get_data(d.VirtualAddress, d.Size)
    if len(raw) != d.Size:
        raise ValueError('truncated relocation directory')
    pos = 0
    with table(out, 'relocations.tsv.zst', 'slot_va stored_u32') as write:
        while pos < len(raw):
            page, size = struct.unpack_from('<II', raw, pos)
            if size < 8 or size % 4 or pos + size > len(raw):
                raise ValueError(f'invalid relocation block at {pos:#x}')
            for (slot,) in struct.iter_unpack('<H', raw[pos + 8 : pos + size]):
                kind = slot >> 12
                if kind == 0:
                    continue
                if kind != 3:
                    raise ValueError(f'unexpected relocation type {kind}')
                rva = page + (slot & 4095)
                value = pe.get_dword_at_rva(rva)
                write(f'{base + rva:#x}\t{hex(value) if value is not None else ""}\n')
            pos += size


ASCII = re.compile(rb'[\x20-\x7e]{4,}')
WIDE = re.compile(rb'(?:[\x20-\x7e]\x00){4,}')
NARROW = re.compile(rb'(?:^|\x00)([\x20-\xff]{4,})(?=\x00)')
JAPANESE = re.compile(r'[\u3040-\u30ff\u4e00-\u9fff]')


def strings(pe, data, out):
    with (
        table(out, 'strings.tsv.zst', 'file_offset va encoding text') as write,
        table(out, 'rtti.tsv', 'va decorated_name') as rtti,
    ):
        for s in pe.sections:
            payload = data[s.PointerToRawData : s.PointerToRawData + s.SizeOfRawData]
            base = pe.OPTIONAL_HEADER.ImageBase + s.VirtualAddress
            for pattern, codec in ((ASCII, 'ascii'), (WIDE, 'utf-16le')):
                for m in pattern.finditer(payload):
                    decoded = m[0].decode(codec)
                    va = base + m.start()
                    write(f'{s.PointerToRawData + m.start():#x}\t{va:#x}\t{codec}\t{escaped(decoded)}\n')
                    if codec == 'ascii' and decoded.startswith(('.?AV', '.?AU', '.?AW')) and decoded.endswith('@@'):
                        rtti(f'{va:#x}\t{escaped(decoded)}\n')
            if s.Name.rstrip(b'\0') not in (b'.data', b'.rdata', b'.rdtail'):
                continue
            for m in NARROW.finditer(payload):
                if m[1].isascii():
                    continue
                for codec in ('utf-8', 'cp932'):
                    try:
                        decoded = m[1].decode(codec)
                    except UnicodeDecodeError:
                        continue
                    if JAPANESE.search(decoded):
                        offset = m.start(1)
                        write(f'{s.PointerToRawData + offset:#x}\t{base + offset:#x}\t{codec}?\t{escaped(decoded)}\n')
                        break


def export(data, out):
    pe = pefile.PE(data=data, fast_load=True)
    pe.parse_data_directories(directories=[0, 1, 2, 6])
    headers(pe, data, out)
    resources(pe, out)
    linkage(pe, out)
    relocations(pe, out)
    strings(pe, data, out)
