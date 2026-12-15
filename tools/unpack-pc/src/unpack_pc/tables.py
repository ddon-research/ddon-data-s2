"""UTF-8 static exports. Each physical line contains exactly one record."""

import hashlib
import json
from contextlib import contextmanager

ZSTD_LEVEL = 22


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def metadata(path, value):
    path.write_text(
        json.dumps(value, ensure_ascii=False, sort_keys=True, indent=2) + '\n', encoding='utf-8', newline='\n'
    )


def escaped(value):
    return (
        str(value)
        .replace('\\', '\\\\')
        .replace('\t', '\\t')
        .replace('\r', '\\r')
        .replace('\n', '\\n')
        .replace('\0', '\\0')
    )


def zstd():
    try:
        from compression import zstd
    except ImportError as e:
        raise RuntimeError('static export needs the project Python 3.14') from e
    return zstd


@contextmanager
def table(root, name, columns):
    path = root / name
    path.parent.mkdir(parents=True, exist_ok=True)
    with zstd().open(path, 'wb', level=ZSTD_LEVEL) if path.suffix == '.zst' else path.open('wb') as stream:

        def write(line):
            stream.write(line.encode('utf-8'))

        write(columns.replace(' ', '\t') + '\n')
        yield write
