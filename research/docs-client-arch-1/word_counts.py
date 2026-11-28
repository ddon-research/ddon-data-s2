# Word count and partial flag per docs page (count only).
import pathlib

root = pathlib.Path('D:/ddon-data-s2/docs')
for p in sorted(root.rglob('*.md')):
    text = p.read_text(encoding='utf-8')
    partial = '!!! warning "Partial"' in text
    print(f'{p.relative_to(root).as_posix()}\t{len(text.split())}\t{"partial" if partial else "-"}')
