"""Change the startup origin of a verified DDON launcher copy."""

import hashlib
import ipaddress
import re

from .profiles import LAUNCHERS

STARTUP = b'https://startup-server.dd-on.jp'
LOCAL = b'http://127.0.0.1:52099'
# File size -> (startup origin offset in .rdata, SHA-256 with the original origin).
RUNNABLES = {item.size: (item.url_offset, item.rebuilt) for item in LAUNCHERS}


def origin(text):
    """The native launcher appends its own path and query to this ASCII string."""
    match = re.fullmatch(r'(https?://)([a-zA-Z0-9.-]+)(?::([0-9]{1,5}))?/?', text)
    if not match:
        raise ValueError('use http://host[:port] or https://host[:port] without a path')
    scheme, host, port = match.groups()
    if port and not 1 <= int(port) <= 65535:
        raise ValueError('port must be 1 through 65535')
    if re.fullmatch(r'[0-9.]+', host):
        ipaddress.IPv4Address(host)
    elif any(not label or label.startswith('-') or label.endswith('-') for label in host.split('.')):
        raise ValueError('invalid hostname')
    address = (scheme + host + (':' + port if port else '')).encode('ascii')
    if len(address) > len(STARTUP):
        raise ValueError(f'origin exceeds the {len(STARTUP)}-byte slot')
    return address


def patch(data, address):
    """Allow retargeting a prior output only if all bytes outside the slot still match."""
    profile = RUNNABLES.get(len(data))
    if not profile:
        raise ValueError('expected a supported runnable launcher')
    offset, expected = profile
    end = offset + len(STARTUP)
    digest = hashlib.sha256()
    digest.update(memoryview(data)[:offset])
    digest.update(STARTUP)
    digest.update(memoryview(data)[end:])
    if digest.hexdigest() != expected or data[end] != 0:
        raise ValueError('unknown executable or changes outside the startup origin')
    replacement = origin(address).ljust(len(STARTUP), b'\0')
    return data[:offset] + replacement + data[end:]


def write(args):
    if args.output.suffix.lower() != '.exe':
        raise ValueError('choose a new .exe output path')
    result = patch(args.source.read_bytes(), args.url)
    with args.output.open('xb') as stream:
        stream.write(result)
    print(args.output, origin(args.url).decode(), hashlib.sha256(result).hexdigest())
