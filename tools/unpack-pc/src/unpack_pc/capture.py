"""Windows capture, PE reconstruction and offline process controls."""

import ctypes
import ctypes.wintypes as w
import hashlib
import json
import math
import os
import re
import shutil
import stat
import struct
import subprocess
import sys
import tempfile
import time
import uuid
from collections import Counter
from contextlib import nullcontext
from pathlib import Path

from . import profiles, session

# PE reading (just what the steps need)

PAGE = 0x1000


def page_up(size):
    return (size + PAGE - 1) & ~(PAGE - 1)


class Pe:
    """Headers of a 32-bit PE held in memory, laid out either as a file or as a mapped image."""

    def __init__(self, data, mapped=False):
        self.data = data
        self.mapped = mapped
        e = struct.unpack_from('<I', data, 0x3C)[0]
        if data[:2] != b'MZ' or data[e : e + 4] != b'PE\0\0':
            raise SystemExit('not a PE file')
        self.nt = e
        self.opt = e + 24
        machine, self.nsec = struct.unpack_from('<HH', data, e + 4)
        size_opt = struct.unpack_from('<H', data, e + 20)[0]
        if machine != 0x14C or struct.unpack_from('<H', data, self.opt)[0] != 0x10B:
            raise SystemExit('not a 32-bit x86 PE')
        self.entry_rva = struct.unpack_from('<I', data, self.opt + 16)[0]
        self.image_base = struct.unpack_from('<I', data, self.opt + 28)[0]
        self.size_of_image = struct.unpack_from('<I', data, self.opt + 56)[0]
        self.dirs = self.opt + 96
        self.sec_table = self.opt + size_opt
        self.sections = []
        for i in range(self.nsec):
            p = self.sec_table + i * 40
            name, vsize, va, rsize, raw = struct.unpack_from('<8sIIII', data, p)
            self.sections.append((name.rstrip(b'\0').decode('latin1'), va, vsize, raw, rsize, p))

    def directory(self, index):
        return struct.unpack_from('<II', self.data, self.dirs + index * 8)

    def offset(self, rva):
        """The offset of an RVA in `data`."""
        if self.mapped:
            return rva
        for _, va, vsize, raw, rsize, _ in self.sections:
            if va <= rva < va + max(vsize, rsize):
                return raw + rva - va
        raise SystemExit(f'RVA 0x{rva:x} is in no section')

    def read(self, rva, n):
        o = self.offset(rva)
        return self.data[o : o + n]

    def u32(self, rva):
        return struct.unpack_from('<I', self.data, self.offset(rva))[0]


def entropy(block):
    if not block:
        return 0.0
    counts, n = Counter(block), len(block)
    return -sum(c / n * math.log2(c / n) for c in counts.values())


# The entry stub

STAGE2 = re.compile(rb'\x90\xbe(....)\xbf(....)\xb9(....)\xf3\xa4\x9d\x61\xe9', re.DOTALL)


class EntryRestore:
    """The shared loader copies saved bytes over the entry point. Boot has a different continuation."""

    def __init__(self, pe):
        self.entry_va = pe.image_base + pe.entry_rva
        code = pe.read(pe.entry_rva, 0x100)
        self.saved_va = self.count = None
        for i, b in enumerate(code[:-5]):
            if b != 0xE9:
                continue
            rel = struct.unpack_from('<i', code, i + 1)[0]
            target = (self.entry_va + i + 5 + rel) & 0xFFFFFFFF
            try:
                rva = target - pe.image_base
                stage2 = pe.read(rva, 24)
            except SystemExit:
                continue
            m = STAGE2.match(stage2)
            if m and struct.unpack('<I', m.group(2))[0] == self.entry_va:
                self.stage2_va = target
                self.saved_va = struct.unpack('<I', m.group(1))[0]
                self.count = struct.unpack('<I', m.group(3))[0]
                break
        if self.saved_va is None:
            raise SystemExit(
                'the entry stub is not the one this tool knows (no `rep movsb` stage that copies saved '
                'bytes over the entry point): see the how-to, "When the stub differs"'
            )
        self.saved = pe.read(self.saved_va - pe.image_base, self.count)


class Stub(EntryRestore):
    """Distinguish the boot continuation from the fall-through to the application CRT."""

    def __init__(self, pe, digest):
        super().__init__(pe)
        saved = self.saved
        self.boot = profiles.PACKED_BOOT.get(digest)
        self.restore_saved = self.boot is not None or digest == profiles.BENCHMARK.source
        if not (saved[0] == 0xE9 and saved[5] == 0xE9 and (self.boot or saved[6:10] == bytes(4))):
            raise SystemExit('the saved bytes do not start with `jmp init; jmp +0`: ' + saved[:16].hex())
        self.hook_va = (self.entry_va + 5 + struct.unpack_from('<i', saved, 1)[0]) & 0xFFFFFFFF
        self.oep_va = self.entry_va + 10
        self.oep_saved_va = self.saved_va + 10
        if self.boot and self.oep_va != pe.image_base + self.boot.entry_rva:
            raise ValueError('unexpected boot handoff')


def inspect(args):
    data = Path(args.exe).read_bytes()
    pe = Pe(data)
    digest = hashlib.sha256(data).hexdigest()
    print('sha256', digest, 'size', len(data))
    build = profiles.PACKED.get(digest) or profiles.RUNNABLE.get(digest)
    if build:
        print('DDON', build.resource, 'verified rebuild' if digest in profiles.RUNNABLE else 'packed original')
        if build == profiles.BENCHMARK:
            print('  Standalone benchmark, no launcher or server required.')
        elif build == profiles.SEASON1:
            print('  Offline startup only. The rebuilt client uses savedata.s01.')
        else:
            print('  exe_version: launcher', profiles.LAUNCHER_VERSION, 'game', build.game_version)
            print(f'  LVer={profiles.LVER} RVer={build.rver}')
    print(f'entry rva 0x{pe.entry_rva:x}, image base 0x{pe.image_base:x}, size of image 0x{pe.size_of_image:x}')
    for name, va, vsize, raw, rsize, _ in pe.sections:
        bits = entropy(data[raw : raw + min(rsize, 0x200000)])
        print(f'  {name:<8} rva 0x{va:08x} vsize 0x{vsize:08x} raw 0x{raw:08x} rsize 0x{rsize:08x} entropy {bits:.2f}')
    from . import functions, urls

    if digest in profiles.PACKED_BOOT:
        print(
            'protected boot helper',
            profiles.PACKED_BOOT[digest].resource,
            'verified application entry',
            hex(Stub(pe, digest).oep_va),
        )
        return
    if digest in profiles.BOOT_VIEWS:
        print('unpacked boot analysis image', profiles.BOOT_VIEWS[digest].resource)
        return
    if digest == profiles.BENCHMARK.before_split:
        print('DDON Benchmark analysis image. Use the rebuilt executable for startup.')
        return
    if digest == profiles.SEASON1.before_split:
        print('DDON 01010004 original analysis image. Use the rebuilt DDO.exe for startup.')
        return
    if digest in functions.VIEW_SHA256.values() or digest in profiles.LAUNCHER_VIEWS:
        print('verified IDA analysis image')
        return
    if len(data) in urls.RUNNABLES:
        urls.patch(data, urls.STARTUP.decode())
        print('verified runnable launcher')
        return
    if digest in profiles.PACKED_LAUNCHERS:
        print('packed launcher', profiles.PACKED_LAUNCHERS[digest].version)
    if digest in profiles.RUNNABLE:
        print(f'original entry point 0x{pe.image_base + pe.entry_rva:x}')
        return
    stub = Stub(pe, digest)
    print(
        f'entry stub: stage 2 at 0x{stub.stage2_va:x} copies {stub.count} saved bytes '
        f'from 0x{stub.saved_va:x} over the entry point 0x{stub.entry_va:x}'
    )
    print(f'  loader routine (the saved first jmp): 0x{stub.hook_va:x}')
    print(f'  original entry point (CRT start): 0x{stub.oep_va:x} = rva 0x{stub.oep_va - pe.image_base:x}')
    print('  CRT start bytes:', stub.saved[10:26].hex())


# Elevation and logging


def is_admin():
    return bool(ctypes.windll.shell32.IsUserAnAdmin())


class ShellExecuteInfo(ctypes.Structure):
    _fields_ = [
        ('cbSize', w.DWORD),
        ('fMask', w.ULONG),
        ('hwnd', w.HWND),
        ('lpVerb', w.LPCWSTR),
        ('lpFile', w.LPCWSTR),
        ('lpParameters', w.LPCWSTR),
        ('lpDirectory', w.LPCWSTR),
        ('nShow', ctypes.c_int),
        ('hInstApp', w.HINSTANCE),
        ('lpIDList', ctypes.c_void_p),
        ('lpClass', w.LPCWSTR),
        ('hkeyClass', w.HKEY),
        ('dwHotKey', w.DWORD),
        ('hIcon', w.HANDLE),
        ('hProcess', w.HANDLE),
    ]


def rerun_elevated(argv):
    """Run the command again as administrator with the same arguments, copy its output here, return its exit code."""
    # A Windows 0700 temp directory grants OWNER RIGHTS. The elevated
    # child's new file can have a different owner. Inherit the user's
    # normal temp ACL and keep exclusive creation in the child.
    log = Path(tempfile.gettempdir()) / f'unpack-pc-{uuid.uuid4().hex}.log'
    try:
        code = elevated_process(argv, str(log))
        if log.exists():
            sys.stdout.write(log.read_text(encoding='utf-8', errors='replace'))
        return code
    finally:
        log.unlink(missing_ok=True)


def elevated_process(argv, log):
    cmd = ['--log', log] + [a for a in argv if a != '--elevate']
    params = subprocess.list2cmdline(['-X', 'utf8', '-I', '-m', 'unpack_pc'] + cmd)
    info = ShellExecuteInfo()
    info.cbSize = ctypes.sizeof(info)
    info.fMask = 0x40  # SEE_MASK_NOCLOSEPROCESS
    info.lpVerb, info.lpFile, info.lpParameters, info.nShow = 'runas', sys.executable, params, 0
    info.lpDirectory = os.getcwd()
    if not ctypes.windll.shell32.ShellExecuteExW(ctypes.byref(info)):
        raise SystemExit('the elevation was refused')
    ctypes.windll.kernel32.WaitForSingleObject(info.hProcess, 0xFFFFFFFF)
    code = w.DWORD()
    ctypes.windll.kernel32.GetExitCodeProcess(info.hProcess, ctypes.byref(code))
    ctypes.windll.kernel32.CloseHandle(info.hProcess)
    return code.value


def need_admin(args):
    if is_admin():
        return
    if args.elevate:
        raise SystemExit(rerun_elevated(sys.argv[1:]))
    raise SystemExit('this step needs an administrator: add --elevate')


# Win32 plumbing

k32 = ctypes.WinDLL('kernel32', use_last_error=True)
u32 = ctypes.WinDLL('user32', use_last_error=True)
k32.OpenThread.restype = w.HANDLE
k32.CreateToolhelp32Snapshot.restype = w.HANDLE
k32.GetFinalPathNameByHandleW.argtypes = [w.HANDLE, w.LPWSTR, w.DWORD, w.DWORD]
CREATE_SUSPENDED = 4


class StartupInfo(ctypes.Structure):
    _fields_ = [
        ('cb', w.DWORD),
        ('r', w.LPWSTR),
        ('d', w.LPWSTR),
        ('t', w.LPWSTR),
        ('x', w.DWORD),
        ('y', w.DWORD),
        ('xs', w.DWORD),
        ('ys', w.DWORD),
        ('xc', w.DWORD),
        ('yc', w.DWORD),
        ('fa', w.DWORD),
        ('fl', w.DWORD),
        ('sw', w.WORD),
        ('cb2', w.WORD),
        ('r2', ctypes.c_void_p),
        ('i', w.HANDLE),
        ('o', w.HANDLE),
        ('e', w.HANDLE),
    ]


class ProcessInfo(ctypes.Structure):
    _fields_ = [('hp', w.HANDLE), ('ht', w.HANDLE), ('pid', w.DWORD), ('tid', w.DWORD)]


class ThreadEntry(ctypes.Structure):
    _fields_ = [
        ('size', w.DWORD),
        ('usage', w.DWORD),
        ('tid', w.DWORD),
        ('pid', w.DWORD),
        ('pri', w.LONG),
        ('dpri', w.LONG),
        ('flags', w.DWORD),
    ]


class ModuleEntry(ctypes.Structure):
    _fields_ = [
        ('size', w.DWORD),
        ('mid', w.DWORD),
        ('pid', w.DWORD),
        ('gcnt', w.DWORD),
        ('pcnt', w.DWORD),
        ('base', ctypes.c_void_p),
        ('bsize', w.DWORD),
        ('h', w.HMODULE),
        ('name', ctypes.c_char * 256),
        ('path', ctypes.c_char * 260),
    ]


class Process:
    def __init__(self, exe, suspended=False):
        si = StartupInfo()
        si.cb = ctypes.sizeof(si)
        self.pi = ProcessInfo()
        flags = CREATE_SUSPENDED if suspended else 0
        if not k32.CreateProcessW(
            None,
            f'"{exe}"',
            None,
            None,
            False,
            flags,
            None,
            os.path.dirname(exe),
            ctypes.byref(si),
            ctypes.byref(self.pi),
        ):
            raise SystemExit(f'CreateProcess failed: {ctypes.get_last_error()}')
        self.pid = self.pi.pid

    def read(self, addr, n):
        buf = ctypes.create_string_buffer(n)
        got = ctypes.c_size_t()
        if k32.ReadProcessMemory(self.pi.hp, ctypes.c_void_p(addr), buf, n, ctypes.byref(got)) and got.value == n:
            return buf.raw
        return None

    def write(self, addr, data):
        old = w.DWORD()
        if not k32.VirtualProtectEx(self.pi.hp, ctypes.c_void_p(addr), len(data), 0x40, ctypes.byref(old)):
            raise SystemExit('VirtualProtectEx failed')
        n = ctypes.c_size_t()
        if not k32.WriteProcessMemory(self.pi.hp, ctypes.c_void_p(addr), data, len(data), ctypes.byref(n)):
            raise SystemExit('WriteProcessMemory failed')

    def resume(self):
        k32.ResumeThread(self.pi.ht)

    def exit_code(self):
        code = w.DWORD()
        k32.GetExitCodeProcess(self.pi.hp, ctypes.byref(code))
        return None if code.value == 259 else code.value

    def eip(self):
        ctx = ctypes.create_string_buffer(716)  # WOW64_CONTEXT
        struct.pack_into('<I', ctx, 0, 0x10001)  # CONTEXT_i386 | CONTEXT_CONTROL
        return struct.unpack_from('<I', ctx, 0xB8)[0] if k32.Wow64GetThreadContext(self.pi.ht, ctx) else None

    def thread_ids(self):
        snap = k32.CreateToolhelp32Snapshot(4, 0)
        te = ThreadEntry()
        te.size = ctypes.sizeof(te)
        tids, ok = [], k32.Thread32First(snap, ctypes.byref(te))
        while ok:
            if te.pid == self.pid:
                tids.append(te.tid)
            ok = k32.Thread32Next(snap, ctypes.byref(te))
        k32.CloseHandle(snap)
        return tids

    def suspend_all(self):
        for tid in self.thread_ids():
            h = k32.OpenThread(0x2, False, tid)
            if not h:
                raise SystemExit('could not open a client thread for capture')
            try:
                if k32.SuspendThread(h) == -1:
                    raise SystemExit('could not suspend a client thread for capture')
            finally:
                k32.CloseHandle(h)

    def module_names(self):
        snap = k32.CreateToolhelp32Snapshot(0x18, self.pid)
        me = ModuleEntry()
        me.size = ctypes.sizeof(me)
        names, ok = [], k32.Module32First(snap, ctypes.byref(me))
        while ok:
            names.append(me.name.decode().lower())
            ok = k32.Module32Next(snap, ctypes.byref(me))
        k32.CloseHandle(snap)
        return names

    def end(self):
        if self.exit_code() is None:
            k32.TerminateProcess(self.pi.hp, 0)
            k32.WaitForSingleObject(self.pi.hp, 5000)
        k32.CloseHandle(self.pi.ht)
        k32.CloseHandle(self.pi.hp)


# dump


def capture(exe, pe, stub, timeout):
    """Read the mapped image at the original entry point and count unreadable pages."""
    proc = Process(exe, suspended=True)
    try:
        original = proc.read(stub.oep_saved_va, 2)
        if original != stub.saved[10:12]:
            raise SystemExit('the suspended process does not hold the saved bytes where the file has them')
        proc.write(
            stub.oep_saved_va, b'\xeb\xfe'
        )  # the CRT start becomes `jmp $` once the stub has copied it: a parking spot for the capture
        proc.resume()
        start = time.time()
        while time.time() - start < timeout:
            code = proc.exit_code()
            if code is not None:
                raise SystemExit(f'the process ended with code 0x{code:x} before the original entry point')
            if proc.eip() == stub.oep_va:
                break
            time.sleep(0.01)
        else:
            raise SystemExit(f'the original entry point was not reached in {timeout}s')
        print(f'reached the original entry point 0x{stub.oep_va:x} after {time.time() - start:.2f}s')
        proc.suspend_all()
        head = proc.read(pe.image_base, PAGE)
        if head is None:
            raise SystemExit('cannot read the mapped PE header')
        size = struct.unpack_from('<I', head, struct.unpack_from('<I', head, 0x3C)[0] + 24 + 56)[0]
        image = bytearray(size)
        unreadable = 0
        for off in range(0, size, PAGE):
            page = proc.read(pe.image_base + off, PAGE)
            if page is None:
                unreadable += 1
            else:
                image[off : off + PAGE] = page
        at = stub.oep_va - pe.image_base
        if image[at : at + 2] != b'\xeb\xfe':
            raise SystemExit('the entry point lost its marker: the image is not at the original entry point')
        image[at : at + 2] = original
        if stub.boot:
            # Boot reaches the same CRT offset through a second jump and a short trampoline.
            target = at + struct.unpack_from('<i', image, at - 4)[0]
            expected = b'\x68' + struct.pack('<I', stub.oep_va) + bytes.fromhex('8d642404ff6424fc')
            if image[target : target + len(expected)] != expected:
                raise ValueError('unexpected boot continuation')
        if stub.restore_saved:
            # Remove the capture marker from the saved copy as well as the live entry.
            saved = stub.oep_saved_va - pe.image_base
            image[saved : saved + 2] = original
            if (
                image[saved - 10 : saved - 10 + stub.count] != stub.saved
                or image[at - 10 : at - 10 + stub.count] != stub.saved
            ):
                raise ValueError('incomplete entry restoration')
        return bytes(image), unreadable
    finally:
        proc.end()


def changed_ranges(first, other):
    """[(start, length)] of the bytes that differ between two equally long images, adjacent bytes merged."""
    out = []
    for off in range(0, len(first), PAGE):
        if first[off : off + PAGE] == other[off : off + PAGE]:
            continue
        for i in range(off, min(off + PAGE, len(first))):
            if first[i] != other[i]:
                if out and out[-1][0] + out[-1][1] == i:
                    out[-1][1] += 1
                else:
                    out.append([i, 1])
    return out


def require_new(*paths):
    seen = set()
    for path in paths:
        if not path:
            continue
        dest = Path(path).resolve()
        if dest in seen or os.path.lexists(path):
            raise SystemExit(f'choose a new output path: {path}')
        if not dest.parent.is_dir():
            raise SystemExit(f'create the output directory first: {dest.parent}')
        seen.add(dest)


def capture_image(client: Path, expected_digest: str, runs: int, timeout: float):
    exe = str(client)
    exe_bytes = client.read_bytes()
    if hashlib.sha256(exe_bytes).hexdigest() != expected_digest:
        raise ValueError('staged executable differs from input')
    pe = Pe(exe_bytes)
    stub = Stub(pe, expected_digest)
    changes = set()
    with session.isolate(exe):
        for run in range(runs):
            sample, unreadable = capture(exe, pe, stub, timeout)
            if unreadable:
                raise SystemExit(f'capture {run + 1} has {unreadable} unreadable pages')
            if run == 0:
                image = sample
            elif len(sample) != len(image):
                raise SystemExit('two captures differ in size')
            else:
                changes.update(map(tuple, changed_ranges(image, sample)))
    volatile = []
    for start, n in sorted(changes):
        if volatile and start <= volatile[-1][0] + volatile[-1][1]:
            lo, length = volatile[-1]
            volatile[-1][1] = max(length, start + n - lo)
        else:
            volatile.append([start, n])
    meta = {
        'entry_rva': stub.oep_va - pe.image_base,
        'unreadable_pages': unreadable,
        'size_of_image': len(image),
        'image_sha256': hashlib.sha256(image).hexdigest(),
        'runs': runs,
        'source_sha256': expected_digest,
        'volatile': volatile,
    }
    print(
        f'captured {len(image)} bytes, '
        f'entry rva 0x{meta["entry_rva"]:x}, {len(volatile)} run-specific byte ranges '
        f'({sum(n for _, n in volatile)} bytes)'
    )
    return image, meta


# build

IMAGE_DIRS = {'import': 1, 'security': 4, 'bound_import': 11, 'iat': 12}


def split_for_twins(img, twin_descriptors):
    """The loader writes the program-table arrays, so the section holding them must be writable; the CRT refuses to
    start (R6002) when the section with its own tables is. So a read-only section that holds arrays is split after
    the last array: the first part writable, the rest as it was."""
    pe = Pe(bytes(img[:PAGE]), mapped=True)
    ends = {}
    for _, _, twin, length in twin_descriptors:
        for idx, (_, va, vsize, _, rsize, _) in enumerate(pe.sections):
            if va <= twin < va + max(vsize, rsize):
                ends[idx] = max(ends.get(idx, 0), twin + 4 * (length + 1))
    n = pe.nsec
    for idx in sorted(ends, reverse=True):
        name, va, vsize, _, rsize, p = pe.sections[idx]
        flags = struct.unpack_from('<I', img, p + 36)[0]
        if flags & 0x80000000:
            continue
        size = page_up(max(vsize, rsize))
        split = page_up(ends[idx])
        if split >= va + size:
            struct.pack_into('<I', img, p + 36, flags | 0x80000000)
            continue
        if pe.sec_table + (n + 2) * 40 > struct.unpack_from('<I', img, pe.opt + 60)[0]:
            raise SystemExit('no room in the headers for another section')
        original = bytes(img[p : p + 40])
        img[p + 40 : pe.sec_table + (n + 1) * 40] = img[p : pe.sec_table + n * 40]
        first_name = (name + 'w')[:8].encode('latin1')
        struct.pack_into(
            '<8sIIIIIIHHI', img, p, first_name, split - va, va, split - va, va, 0, 0, 0, 0, flags | 0x80000000
        )
        rest = bytearray(original)
        struct.pack_into('<IIII', rest, 8, va + size - split, split, va + size - split, split)
        img[p + 40 : p + 80] = rest
        n += 1
        struct.pack_into('<H', img, pe.nt + 6, n)


def add_twin_imports(img, old_descriptors, twin_descriptors, last):
    """Append a section `.imp2` with a second import directory: the old descriptors, then one per program-table array
    (its own name table cut to the array's length), so the loader fills both tables whichever one the code calls through.
    Returns the new SizeOfImage."""
    pe = Pe(bytes(img[:PAGE]), mapped=True)  # the headers as they are now (a section may have been split)
    count = len(old_descriptors) + len(twin_descriptors)
    table = (count + 1) * 20
    offsets, size = [], table
    for _, _, _, length in twin_descriptors:
        offsets.append(size)
        size += (length + 1) * 4
    raw = page_up(size)
    header = pe.sec_table + pe.nsec * 40
    if header + 40 > struct.unpack_from('<I', img, pe.opt + 60)[0]:
        raise SystemExit('no room in the headers for another section')
    body = bytearray(raw)
    for i, d in enumerate(old_descriptors):
        body[i * 20 : i * 20 + 20] = d
    for k, ((name, oft, twin, length), off) in enumerate(zip(twin_descriptors, offsets)):
        for i in range(length):
            struct.pack_into('<I', body, off + 4 * i, struct.unpack_from('<I', img, oft + 4 * i)[0])
        struct.pack_into('<IIIII', body, (len(old_descriptors) + k) * 20, last + off, 0, 0, name, twin)
    img += bytes(max(0, last - len(img)))
    img += body
    struct.pack_into('<8sIIIIIIHHI', img, header, b'.imp2', raw, last, raw, last, 0, 0, 0, 0, 0xC0000040)
    struct.pack_into('<H', img, pe.nt + 6, pe.nsec + 1)
    struct.pack_into('<I', img, pe.opt + 56, last + raw)
    struct.pack_into('<II', img, pe.dirs + IMAGE_DIRS['import'] * 8, last, table)
    return last + raw


def build_pe(image, entry_rva, volatile=()):
    """The mapped `image` as a PE file whose bytes depend only on the image's static content."""
    img = bytearray(image)
    for start, length in volatile:  # run-specific bytes: zero, so two runs give one file
        img[start : start + length] = bytes(length)
    pe = Pe(bytes(img), mapped=True)
    last = 0
    for name, va, vsize, _, rsize, p in pe.sections:
        raw = page_up(max(vsize, rsize))
        struct.pack_into('<II', img, p + 16, raw, va)  # SizeOfRawData, PointerToRawData: the section's RVA
        flags = struct.unpack_from('<I', img, p + 36)[0]
        # The restored code runs from sections named .reloc and rewrites .text while it runs, so every section gains execute and,
        # except .rdata, write. .rdata stays read-only: the CRT's _IsNonwritableInCurrentImage reads it, and a
        # writable one stops the start with R6002.
        flags |= 0x20000000 | (0 if name == '.rdata' else 0x80000000)
        struct.pack_into('<I', img, p + 36, flags)
        last = max(last, va + raw)
    img += bytes(max(0, last - len(img)))
    opt = pe.opt
    struct.pack_into('<I', img, opt + 16, entry_rva)
    struct.pack_into('<I', img, opt + 36, PAGE)  # FileAlignment = SectionAlignment
    struct.pack_into('<I', img, opt + 56, last)  # SizeOfImage, page aligned
    struct.pack_into('<I', img, opt + 60, 0x400)  # SizeOfHeaders
    struct.pack_into('<I', img, opt + 64, 0)  # CheckSum
    for index in (IMAGE_DIRS['security'], IMAGE_DIRS['bound_import']):
        struct.pack_into('<II', img, pe.dirs + index * 8, 0, 0)
    # The import descriptors. The code calls through the loader stage's copy of the import table, which the
    # descriptors point at: it stays, and every slot becomes its name-table value (the loader fills the real
    # addresses, and this boot's addresses stay out of the file). May also calls through the table
    # at the start of .rdata. Its shorter arrays need their own descriptors.
    imp_rva, _ = pe.directory(IMAGE_DIRS['import'])
    iat_start, iat_size = pe.directory(IMAGE_DIRS['iat'])
    data_sections = [(va, va + max(vsize, rsize)) for name, va, vsize, _, rsize, _ in pe.sections if name != '.text']

    def u32_at(offset):
        return struct.unpack_from('<I', img, offset)[0]

    d = imp_rva
    slots = twins = 0
    old_descriptors, twin_descriptors = [], []
    while True:
        oft, _, _, name, ft = struct.unpack_from('<IIIII', img, d)
        if name == 0:
            break
        if oft == 0:
            raise SystemExit('an import descriptor has no INT: the names are gone')
        names = 0  # the name table is the authority on how many slots there are: a slot can read 0 in the capture
        while u32_at(oft + 4 * names):
            names += 1
        resolved = [u32_at(ft + 4 * i) for i in range(names)]
        twin, twin_len = None, 0
        for lo, hi in (
            data_sections if resolved and resolved[0] else ()
        ):  # the longest prefix of this descriptor's slots found as an array elsewhere
            o = lo
            while True:
                o = img.find(struct.pack('<I', resolved[0]), o, hi)
                if o < 0:
                    break
                if o % 4 == 0 and not (iat_start <= o < iat_start + iat_size):
                    n = 0
                    while n < len(resolved) and u32_at(o + 4 * n) == resolved[n]:
                        n += 1
                    if n > twin_len:
                        twin, twin_len = o, n
                    if n == len(resolved):
                        break
                o += 4
        old_descriptors.append(bytes(img[d : d + 20]))
        if twin is not None:
            twins += 1
            twin_descriptors.append((name, oft, twin, twin_len))
            for i in range(twin_len):
                struct.pack_into('<I', img, twin + 4 * i, u32_at(oft + 4 * i))
        for i in range(len(resolved)):
            struct.pack_into('<I', img, ft + 4 * i, u32_at(oft + 4 * i))
        slots += len(resolved)
        struct.pack_into('<II', img, d + 4, 0, 0)  # TimeDateStamp, ForwarderChain: unbound
        d += 20
    if twin_descriptors:
        split_for_twins(img, twin_descriptors)
        last = add_twin_imports(img, old_descriptors, twin_descriptors, last)
    return bytes(img[:last]), slots, twins


def rebuild(image, meta):
    """Rebuild captures from known PC profiles and verify their expected hashes."""
    if not isinstance(meta, dict) or not isinstance(meta.get('source_sha256'), str):
        raise ValueError('invalid capture sidecar')
    build = profiles.PACKED.get(meta['source_sha256'])
    boot = profiles.PACKED_BOOT.get(meta['source_sha256'])
    if not build and not boot and meta['source_sha256'] not in profiles.PACKED_LAUNCHERS:
        raise ValueError('unrecognized source build')
    if meta.get('run_for'):
        raise ValueError('late snapshot rejected, use an original entry point capture')
    if meta.get('unreadable_pages') != 0 or meta.get('size_of_image') != len(image):
        raise ValueError('incomplete capture')
    if hashlib.sha256(image).hexdigest() != meta.get('image_sha256'):
        raise ValueError('capture does not match its sidecar')
    entry = meta.get('entry_rva')
    if type(entry) is not int or not 0 <= entry < len(image):
        raise ValueError('invalid capture entry RVA')
    if build and entry != build.oep_rva:
        raise ValueError('expected OEP capture for ' + build.resource)
    volatile = meta.get('volatile')
    if not isinstance(volatile, list):
        raise ValueError('expected volatile byte ranges')
    for span in volatile:
        if not isinstance(span, list) or len(span) != 2 or not all(type(n) is int for n in span):
            raise ValueError('invalid volatile byte range')
        start, length = span
        if start < 0 or length <= 0 or start + length > len(image):
            raise ValueError('invalid volatile byte range')
    if boot and entry != boot.entry_rva:
        raise ValueError('wrong boot entry')
    if boot or build == profiles.BENCHMARK:
        # Matching bytes inside the value and its complement can escape the sample diff.
        pair = boot.pair_rva if boot else 0x17A6EC8
        kind = 'boot' if boot else 'benchmark'
        if pair + 8 > len(image):
            raise ValueError(f'truncated {kind} capture')
        value, inverse = struct.unpack_from('<II', image, pair)
        if value ^ inverse != 0xFFFFFFFF or (boot and any(a < pair or a + n > pair + 8 for a, n in volatile)):
            raise ValueError(f'unexpected {kind} capture state')
        volatile = [*volatile, [pair, 8]]
    out, slots, twins = build_pe(image, entry, volatile)
    if build:
        out = profiles.finish(out, Pe(out), build)
    if boot:
        if hashlib.sha256(out).hexdigest() != boot.view:
            raise ValueError('unexpected boot analysis image')
        return f'boot {boot.resource}', slots, twins, out
    return build.resource if build else None, slots, twins, out


# stage: a working folder with the client's data

COPIED = {'usershader'}  # the game may write here: a private copy
STAGE_RECORD = 'ddon-stage.json'


def stage(game: Path, work: Path, exe: Path, *, private=()):
    import _winapi

    game, work = game.resolve(strict=True), work.absolute()
    if not game.is_dir() or work.resolve().is_relative_to(game):
        raise ValueError('choose an existing game folder and a work folder outside it')
    if exe.suffix.lower() != '.exe':
        raise ValueError('stage an executable, never the IDA .pe')
    digest = hashlib.sha256(exe.read_bytes()).hexdigest()
    build = profiles.PACKED.get(digest) or profiles.RUNNABLE.get(digest)
    if build:
        session.check_resources(game, build)
    if os.path.lexists(work):
        raise SystemExit(f'choose a new work folder: {work}')
    assets = game / 'nativePC'
    copied = COPIED.union(private)
    links = sorted(p.name for p in assets.iterdir() if p.is_dir() and p.name.lower() not in copied)
    (work / 'temp').mkdir(parents=True)
    (work / 'nativePC').mkdir()
    record = {'source': str(assets.resolve()), 'work': str(work.resolve()), 'junctions': links}
    with (work / STAGE_RECORD).open('x', encoding='utf-8') as f:
        json.dump(record, f, indent=2)
    for src in assets.iterdir():
        dst = work / 'nativePC' / src.name
        if src.name in links:
            _winapi.CreateJunction(str(src), str(dst))
        elif src.is_dir():
            shutil.copytree(src, dst)
        else:
            shutil.copy2(src, dst)
    if (game / 'dlinfo').is_dir():
        shutil.copytree(game / 'dlinfo', work / 'dlinfo')
    for ini in game.glob('*.ini'):
        if ini.is_file():
            shutil.copy2(ini, work / ini.name)
    shutil.copy2(exe, work / (build.filename if build else 'DDO.exe'))
    print(f'staged {work}: {len(links)} linked asset directories, writes through links change original files')


def detach(work: Path):
    """Preflight every recorded link. Never walk or recursively remove a linked tree."""
    root = work.resolve(strict=True)
    record = json.loads((root / STAGE_RECORD).read_text(encoding='utf-8'))
    assets = root / 'nativePC'
    if root != Path(record['work']) or assets.resolve(strict=True) != assets:
        raise ValueError('staging folder moved or nativePC was redirected')
    checked = []
    for name in record['junctions']:
        if not name or Path(name).name != name or name in ('.', '..') or name.lower() in COPIED:
            raise ValueError('invalid junction record')
        link = assets / name
        if not os.path.lexists(link):
            continue
        if getattr(link.lstat(), 'st_reparse_tag', None) != stat.IO_REPARSE_TAG_MOUNT_POINT or link.resolve(
            strict=True
        ) != (Path(record['source']) / name).resolve(strict=True):
            raise ValueError(f'not the original junction: {link}')
        checked.append(link)
    for link in checked:
        print('detaching', link)
        link.rmdir()  # RemoveDirectory on a junction removes only the link.
    print(f'detached {len(checked)} junctions, kept all private files')


# run


def config_path(exe):
    product = "Dragon's Dogma Online"
    if Path(exe).name.casefold() == profiles.BENCHMARK.filename.casefold():
        product += ' Benchmark'
    return Path(os.environ['LOCALAPPDATA']) / 'CAPCOM' / product / 'config.ini'


def windows_of(pid):
    found = []
    callback = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)

    def visit(h, _):
        owner = w.DWORD()
        u32.GetWindowThreadProcessId(h, ctypes.byref(owner))
        if owner.value == pid and u32.IsWindowVisible(h):
            title, cls = ctypes.create_unicode_buffer(200), ctypes.create_unicode_buffer(100)
            u32.GetWindowTextW(h, title, 200)
            u32.GetClassNameW(h, cls, 100)
            text = ''
            if cls.value == '#32770':  # a dialog: its texts say what failed
                texts = []

                def child(hh, _):
                    t = ctypes.create_unicode_buffer(2000)
                    u32.GetWindowTextW(hh, t, 2000)
                    if t.value:
                        texts.append(t.value.replace('\r', ' ').replace('\n', ' '))
                    return True

                u32.EnumChildWindows(h, callback(child), 0)
                text = ' | '.join(texts)
            found.append((cls.value, title.value, text))
        return True

    u32.EnumWindows(callback(visit), 0)
    return found


def main_window(pid):
    """The first visible top-level window of `pid`, or None."""
    found = [None]
    callback = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)

    def visit(h, _):
        owner = w.DWORD()
        u32.GetWindowThreadProcessId(h, ctypes.byref(owner))
        if owner.value == pid and u32.IsWindowVisible(h):
            cls = ctypes.create_unicode_buffer(100)
            u32.GetClassNameW(h, cls, 100)
            if cls.value != '#32770':  # skip dialogs; take the game's own window
                found[0] = h
                return False
        return True

    u32.EnumWindows(callback(visit), 0)
    return found[0]


def screenshot(hwnd, path):
    """Save `hwnd`'s client area as a 24-bit BMP at `path`.

    Captured from the desktop (BitBlt from the screen DC at the window's screen position), not
    PrintWindow on the window's own DC: PrintWindow only sees GDI drawing, and a D3D9 swap chain is
    composited straight to the desktop, bypassing GDI, so PrintWindow reads back solid black for it.
    This needs the window to be actually visible on screen (not occluded, not minimized).
    """
    gdi = ctypes.WinDLL('gdi32', use_last_error=True)
    rect = w.RECT()
    u32.GetClientRect(hwnd, ctypes.byref(rect))
    width, height = rect.right - rect.left, rect.bottom - rect.top
    if width <= 0 or height <= 0:
        return False
    origin = w.POINT(0, 0)
    u32.ClientToScreen(hwnd, ctypes.byref(origin))
    hdc_screen = u32.GetDC(0)
    hdc = gdi.CreateCompatibleDC(hdc_screen)
    bitmap = gdi.CreateCompatibleBitmap(hdc_screen, width, height)
    gdi.SelectObject(hdc, bitmap)
    SRCCOPY = 0x00CC0020
    ok = gdi.BitBlt(hdc, 0, 0, width, height, hdc_screen, origin.x, origin.y, SRCCOPY)
    u32.ReleaseDC(0, hdc_screen)

    class BITMAPINFOHEADER(ctypes.Structure):
        _fields_ = [
            ('size', w.DWORD),
            ('width', w.LONG),
            ('height', w.LONG),
            ('planes', w.WORD),
            ('bitcount', w.WORD),
            ('compression', w.DWORD),
            ('size_image', w.DWORD),
            ('xppm', w.LONG),
            ('yppm', w.LONG),
            ('clr_used', w.DWORD),
            ('clr_important', w.DWORD),
        ]

    bi = BITMAPINFOHEADER()
    bi.size = ctypes.sizeof(bi)
    bi.width, bi.height, bi.planes, bi.bitcount = width, height, 1, 24
    stride = (width * 3 + 3) & ~3
    buf = ctypes.create_string_buffer(stride * height)
    gdi.GetDIBits(hdc, bitmap, 0, height, buf, ctypes.byref(bi), 0)
    gdi.DeleteObject(bitmap)
    gdi.DeleteDC(hdc)
    file_header = struct.pack('<2sIHHI', b'BM', 14 + 40 + len(buf.raw), 0, 0, 14 + 40)
    info_header = struct.pack('<IiiHHIIiiII', 40, width, height, 1, 24, 0, len(buf.raw), 0, 0, 0, 0)
    with open(path, 'wb') as f:
        f.write(file_header + info_header + buf.raw)
    return bool(ok)


def windowed_config(original):
    text = original.decode('latin1')
    text = re.sub(r'(?m)^ScreenMode=.*$', 'ScreenMode=Window', text)
    text = re.sub(r'(?m)^WindowSize=.*$', 'WindowSize=1280x720', text)
    return text.encode('latin1')


def run(args):
    if Path(args.exe).suffix.lower() != '.exe':
        raise ValueError('run expects an executable, never the IDA .pe')
    need_admin(args)
    exe = os.path.abspath(args.exe)
    dumps = session.crash_dumps(args.crash_dumps.resolve(), args.exe.name) if args.crash_dumps else nullcontext()
    with session.isolate(exe), dumps:
        run_offline(args, exe)


def run_offline(args, exe):
    backup = None
    proc = None
    if args.windowed:
        config = config_path(exe)
        if not config.exists():
            raise SystemExit(f'no config at {config}: start the program once, or run without --windowed')
        backup = config.read_bytes()
    try:
        if backup is not None:
            config.write_bytes(windowed_config(backup))
        proc = Process(exe)
        start, last = time.time(), None
        shots_taken = set()
        while time.time() - start < args.seconds:
            code = proc.exit_code()
            state = (code, tuple(windows_of(proc.pid)))
            if state != last:
                status = 'running' if code is None else f'exit 0x{code:x}'
                print(f'{time.time() - start:5.1f}s {status} windows={list(state[1])}')
                last = state
            for at in args.screenshot_at:
                if time.time() - start >= at and at not in shots_taken:
                    shots_taken.add(at)
                    if code is None:
                        hwnd = main_window(proc.pid)
                        path = args.screenshot % at if '%' in args.screenshot else f'{args.screenshot}.{int(at)}s.bmp'
                        ok = hwnd and hwnd == u32.GetForegroundWindow() and screenshot(hwnd, path)
                        result = path if ok else 'skipped (window in background or capture failed)'
                        print(f'  screenshot at {at:g}s: {result}')
            if code is not None:
                break
            time.sleep(0.25)
        if proc.exit_code() is None:
            names = proc.module_names()
            modules = sorted(n for n in names if n.startswith(('d3d', 'dinput', 'xinput', 'xaudio', 'ws2', 'winhttp')))
            print(
                f'alive at {args.seconds:.0f}s: {len(proc.thread_ids())} threads, {len(names)} modules, '
                f'graphics, input, audio and network DLLs: {modules}'
            )
        else:
            raise SystemExit('client exited before the smoke test ended')
    finally:
        if proc is not None:
            proc.end()
        if backup is not None:
            config.write_bytes(backup)
            print(f'restored {config} (sha256 {hashlib.sha256(backup).hexdigest()})')
