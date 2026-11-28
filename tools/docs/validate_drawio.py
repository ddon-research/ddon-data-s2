"""The draw.io diagrams under docs/: each docs/diagrams/<name>.drawio beside its <name>.svg export.

A port of the reconstructor's `cargo xtask` diagram check (xtask/src/diagrams.rs and
diagrams/source.rs at 2bf7cb2af358, DRAWIO-1), so this repository's check and its Pages workflow
need neither the reconstructor nor draw.io. Only `cargo xtask diagrams-export --dir <this docs>`
in the reconstructor writes an export; this script only reads. What a pair must be:

- paired: every .drawio has its .svg, every .svg in docs/diagrams/ has its .drawio, and a page
  embeds the .svg;
- fresh: the SVG root's data-source-sha256 is the SHA-256 of the source with CRLF read as LF;
- well formed: draw.io's "Generating files" structure (one root cell 0, a layer 1, each cell a
  vertex or an edge with a geometry, edges whose ends exist), uncompressed, no page theme;
- in the palette: every *Color is default, none or a light-dark() pair of the categories in
  docs/stylesheets/ddon-palette.css (the site's own tokens, so the colours are defined once);
  no gradient, image, sketch or comic style, no fixed colour in a label; a diagram with more
  than one category or a dashed line carries a legend: a container with id "legend" and cells in it;
- light: an SVG of at most 256 KiB with no data: URI, no <image> and no embedded source.

Run: uv run --project tools/docs --locked python tools/docs/validate_drawio.py
"""

import hashlib
import re
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DOCS = ROOT / "docs"
DIAGRAMS = DOCS / "diagrams"
PALETTE_CSS = DOCS / "stylesheets" / "ddon-palette.css"
SVG_CAP = 256 * 1024
STAMP = "data-source-sha256"
LEGEND = "legend"
REFUSED = {"sketch": "the hand-drawn style", "comic": "the hand-drawn style"}


def normalized(value):
    return "".join(value.split()).lower()


def palette():
    """Category name -> its light-dark() pairs, from the light (:root) and dark (slate) blocks."""
    css = PALETTE_CSS.read_text(encoding="utf-8")
    light_block, _, dark_block = css.partition('[data-md-color-scheme="slate"]')
    token = re.compile(r"--ddon-([a-z]+)-(fill|stroke|text):\s*(#[0-9a-fA-F]{3,8})")
    light = {(m[0], m[1]): m[2] for m in token.findall(light_block)}
    dark = {(m[0], m[1]): m[2] for m in token.findall(dark_block)}
    pairs = {}
    for key, value in light.items():
        if key in dark:
            pairs[normalized(f"light-dark({value}, {dark[key]})")] = key[0]
    if not pairs:
        sys.exit(f"{PALETTE_CSS}: no --ddon-* light and dark tokens")
    return pairs


def has_data_uri(text):
    return re.search(r"data:[A-Za-z0-9-]+/", text) is not None


def style(text):
    entries = {}
    for entry in text.split(";"):
        if entry.strip():
            key, _, value = entry.partition("=")
            entries[key] = value
    return entries


def fixed_colour_in_label(value):
    lower = value.lower()
    return "rgb(" in lower or "color=" in lower or "color:" in lower or re.search(r"#[0-9a-f]{3}", lower) is not None


def source_findings(text, pairs):
    try:
        root = ET.fromstring(text)
    except ET.ParseError as error:
        return [f"not well-formed XML: {error}"]
    found = []
    if has_data_uri(text):
        found.append("holds a `data:` URI: no embedded image")
    if root.tag != "mxfile":
        return found + [f"its root is <{root.tag}>, not <mxfile>"]
    pages = root.findall("diagram")
    if not pages:
        found.append("no <diagram> page")
    seen = set()
    for page in pages:
        label = f"page {page.get('id', '')!r}"
        if not page.get("id") or page.get("name") is None:
            found.append(f"{label}: a <diagram> needs an id and a name")
        if page.get("id") in seen:
            found.append(f"{label}: a second page with this id")
        seen.add(page.get("id"))
        model = page.find("mxGraphModel")
        if model is None:
            compressed = bool((page.text or "").strip())
            found.append(f"{label}: compressed; save it uncompressed" if compressed else f"{label}: no <mxGraphModel>")
            continue
        found.extend(f"{label}: {finding}" for finding in model_findings(model, pairs))
    return found


def model_findings(model, pairs):
    found = []
    if model.get("style") is not None:
        found.append("a page theme (`style` on <mxGraphModel>): use the palette")
    if model.get("extFonts") is not None:
        found.append("web fonts (`extFonts`) load from the network")
    background = model.get("background")
    if background not in (None, "none") and normalized(background) not in pairs:
        found.append(f"the page background {background!r} is outside the palette")
    root = model.find("root")
    if root is None:
        return found + ["no <root>"]
    cells = []
    for node in root:
        cell = node if node.tag == "mxCell" else node.find("mxCell")
        if cell is None:
            found.append(f"a <{node.tag}> in <root> that is no cell")
            continue
        if node.get("id") is None:
            found.append("a cell without an id")
            continue
        cells.append((node.get("id"), node, cell))
    ids = {cell_id: cell for cell_id, _, cell in cells}
    if len(ids) != len(cells):
        found.append("two cells share an id")
    if "0" not in ids or ids["0"].get("parent") is not None:
        found.append("no root cell `0` without a parent")
    if "1" not in ids or ids["1"].get("parent") != "0":
        found.append("no layer `1` with parent `0`")
    categories, dashed = set(), False
    for cell_id, outer, cell in cells:
        name = f"cell {cell_id!r}"
        parent = cell.get("parent")
        if parent == cell_id:
            found.append(f"{name}: its own parent")
        elif parent is not None and parent not in ids:
            found.append(f"{name}: its parent {parent!r} is no cell")
        entries = style(cell.get("style", ""))
        dashed |= entries.get("dashed") == "1"
        found.extend(f"{name}: {finding}" for finding in style_findings(entries, pairs, categories))
        if fixed_colour_in_label(outer.get("value") or outer.get("label") or ""):
            found.append(f"{name}: a fixed colour in its label: style the cell with the palette")
        if parent in (None, "0"):
            continue
        vertex, edge = cell.get("vertex") == "1", cell.get("edge") == "1"
        if vertex == edge:
            found.append(f'{name}: needs exactly one of vertex="1" and edge="1"')
        geometry = next((g for g in cell.findall("mxGeometry") if g.get("as") == "geometry"), None)
        if geometry is None:
            found.append(f'{name}: no <mxGeometry as="geometry">')
            continue
        if edge:
            for end, point in (("source", "sourcePoint"), ("target", "targetPoint")):
                other = cell.get(end)
                if other is not None and other not in ids:
                    found.append(f"{name}: its {end} {other!r} is no cell")
                elif other is None and not any(p.get("as") == point for p in geometry.findall("mxPoint")):
                    found.append(f"{name}: no {end} and no {point}")
    if len(categories) > 1 or dashed:
        if LEGEND not in ids or not any(cell.get("parent") == LEGEND for _, _, cell in cells):
            found.append(f"its own visual language ({len(categories)} palette categories"
                         f"{', dashed lines' if dashed else ''}) and no legend: a container with id "
                         f"`{LEGEND}` and a cell per meaning")
    return found


def style_findings(entries, pairs, categories):
    found = []
    if "image" in entries or entries.get("shape") == "image":
        found.append("`image`: an embedded or linked image")
    for key, reason in REFUSED.items():
        if entries.get(key, "0") != "0":
            found.append(f"`{key}`: {reason}, decoration with no meaning")
    for key, value in entries.items():
        if not key.endswith("Color") or value in ("default", "none"):
            continue
        if key == "gradientColor":
            found.append("`gradientColor`: a gradient, decoration with no meaning")
        elif normalized(value) in pairs:
            categories.add(pairs[normalized(value)])
        else:
            found.append(f"`{key}={value}` is outside the palette (`default`, `none` or a pair of {PALETTE_CSS.relative_to(ROOT).as_posix()})")
    return found


def svg_findings(svg, expected):
    found = []
    if len(svg) > SVG_CAP:
        found.append(f"{len(svg)} bytes, over the cap of {SVG_CAP}: split the diagram")
    try:
        text = svg.decode("utf-8")
    except UnicodeDecodeError:
        return found + ["not UTF-8"]
    if has_data_uri(text):
        found.append("holds a `data:` URI: no embedded image or font")
    try:
        root = ET.fromstring(re.sub(r"<!DOCTYPE[^>]*>", "", text, count=1))
    except ET.ParseError as error:
        return found + [f"not well-formed XML: {error}"]
    if root.tag.rpartition("}")[2] != "svg":
        found.append(f"its root is <{root.tag}>, not <svg>")
    if root.get("content") is not None:
        found.append("embeds its source (a root `content` attribute): export without -e")
    if any(node.tag.rpartition("}")[2] == "image" for node in root.iter()):
        found.append("holds an <image>")
    stamp = root.get(STAMP)
    if stamp is None:
        found.append(f"has no {STAMP} stamp (run `cargo xtask diagrams-export --dir <this docs>`)")
    elif stamp != expected:
        found.append(f"stale: stamped {stamp}, its source is {expected} (run `cargo xtask diagrams-export --dir <this docs>`)")
    return found


def main():
    pairs = palette()
    sources = {p.stem: p for p in DIAGRAMS.glob("*.drawio")}
    exports = {p.stem: p for p in DIAGRAMS.glob("*.svg")}
    stray = sorted(p.relative_to(DOCS).as_posix() for p in DOCS.rglob("*.drawio") if p.parent != DIAGRAMS)
    pages = "\n".join(p.read_text(encoding="utf-8") for p in DOCS.rglob("*.md"))
    found = [f"{name}: a draw.io source outside docs/diagrams/" for name in stray]
    for name in sorted(set(sources) | set(exports)):
        label = f"docs/diagrams/{name}"
        if name not in sources:
            found.append(f"{label}.svg: no {name}.drawio beside it")
            continue
        source = sources[name].read_bytes()
        try:
            found.extend(f"{label}.drawio: {f}" for f in source_findings(source.decode("utf-8"), pairs))
        except UnicodeDecodeError:
            found.append(f"{label}.drawio: not UTF-8")
        if name not in exports:
            found.append(f"{label}.drawio: no {name}.svg beside it (run `cargo xtask diagrams-export --dir <this docs>`)")
            continue
        expected = hashlib.sha256(source.replace(b"\r\n", b"\n")).hexdigest()
        found.extend(f"{label}.svg: {f}" for f in svg_findings(exports[name].read_bytes(), expected))
        if f"diagrams/{name}.svg" not in pages:
            found.append(f"{label}.svg: no page embeds it")
    for finding in found:
        print(finding, file=sys.stderr)
    print(f"Checked {len(sources)} draw.io diagrams against {len(set(pairs.values()))} palette categories; {len(found)} findings.")
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(main())
