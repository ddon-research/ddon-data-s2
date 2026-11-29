"""Source links: a page's mention of a source file links to that file on GitHub.

A page names a file of the repository as a link from the repository's root whose text is the
short path, `` [`crates/x/src/y.rs:12`](/crates/x/src/y.rs#L12) ``, which GitHub and an editor
resolve from the root, so the Markdown reads and clicks the same in both. At build time this
module, a Python-Markdown extension, turns each such link (and a relative one that leaves the docs
directory) into `https://github.com/<owner>/<repo>/blob/<commit>/<path>#L12`: the owner and
repository from `git remote get-url origin`, the commit from `git rev-parse HEAD`, so the line
numbers are those of the commit the site was built from. It also links each code span that names
a tracked file outside a link and a code block: a Markdown file outside the docs stays such a
span in the page, since Zensical validates every link to a `.md` file as a page. A short mention
is found under the `roots` the options list. A file in another repository (`others`) has no path
in this one, so it is mentioned with that repository's prefix and linked at its named ref; a
repository whose visibility is `private` is never linked.

The same module, run as a program from the repository's root:

    python -m <module> check     every source link and every code-span mention with a line names
                                 a tracked file, its lines lie within it, and no link goes into a
                                 private repository (the docs check runs it)
    python -m <module> rewrite   turns each code-span mention of a tracked file into its link
    python -m <module> build ... writes the stamp of the links' inputs that zensical.toml watches,
                                 then runs `zensical build ...` in this process

All read the extension's options from zensical.toml, so the build and the scripts agree. The
twin of this file is the other site's copy (the reconstructor's
`tools/documentation/source_links.py`, the client docs' `tools/docs/source_links.py`); a change
to one goes to both.
"""

from __future__ import annotations

import hashlib
import html
import posixpath
import re
import subprocess
import sys
import tomllib
import xml.etree.ElementTree as etree
from dataclasses import dataclass, field
from pathlib import Path

from markdown import Extension
from markdown.treeprocessors import Treeprocessor
from markdown.util import HTML_PLACEHOLDER_RE

# A code span's text that names a path: segments of path characters joined by `/`, optionally a
# line (`:12`) or a range (`:12-40`). A glob, a space or a backslash is never a path.
MENTION = re.compile(r"(?P<path>[\w.@+-]+(?:/[\w.@+-]+)*/?)(?::(?P<first>\d+)(?:-(?P<last>\d+))?)?")
# A GitHub file address: owner/repo, blob or tree, the ref, the path, an optional line anchor.
GITHUB = re.compile(
    r"https://github\.com/(?P<slug>[\w.-]+/[\w.-]+)/(?:blob|tree)/(?P<ref>[^/#]+)/(?P<path>[^#?]*)(?:\?plain=1)?"
    r"(?:#L(?P<first>\d+)(?:-L(?P<last>\d+))?)?$"
)
FENCE = re.compile(r"^\s*(?P<mark>`{3,}|~{3,})")
# An inline link or image, `[text](target)`, the text holding at most one level of brackets.
INLINE_LINK = re.compile(r"!?\[(?P<text>(?:[^\[\]]|\[[^\[\]]*\])*)\]\((?P<target>[^()\s]*(?:\([^()]*\))?[^()\s]*)(?:\s+\"[^\"]*\")?\)")
# A reference-style link, `[text][label]`, and a link definition, `[label]: target`.
REFERENCE_LINK = re.compile(r"\[(?:[^\[\]]|\[[^\[\]]*\])*\]\[[^\]]*\]")
DEFINITION = re.compile(r"^\s{0,3}\[[^\]]+\]:\s")
CODE_SPAN = re.compile(r"(?<!`)(?P<ticks>`+)(?!`)(?P<text>.+?)(?<!`)(?P=ticks)(?!`)")
# A generator's markers: a region's edges, and a page it writes whole.
GENERATED_REGION = re.compile(r"^\s*<!-- [\w-]+:[\w-]+ (?P<edge>begin|end) -->")
GENERATED_PAGE = re.compile(r"^\s*<!-- generated: ")
# Lines whose text is a title, not Markdown inline content: admonitions, details, content tabs.
TITLE_LINE = re.compile(r"^\s*(?:!!!|\?\?\?\+?|===)")


@dataclass(frozen=True)
class Other:
    """A repository a page may link into: its GitHub slug, the ref its links name, the prefix a
    mention of it starts with, its visibility, and an optional local checkout the check reads."""

    repo: str
    ref: str
    mention: str
    visibility: str
    checkout: str | None = None


@dataclass(frozen=True)
class Options:
    """The extension's options (zensical.toml): the directories a short mention is found under,
    the root first, the other repositories, and the pages a generator writes, which the rewrite
    leaves to it (the build links their spans all the same)."""

    roots: tuple[str, ...] = ("",)
    others: tuple[Other, ...] = ()
    generated: tuple[str, ...] = ()

    @staticmethod
    def parse(table: dict) -> Options:
        others = tuple(Other(**entry) for entry in table.get("others", []))
        for other in others:
            if other.visibility not in ("public", "private"):
                raise ValueError(f"source_links: {other.repo}: visibility must be public or private")
        roots = tuple(table.get("roots", [""]))
        return Options(roots=roots, others=others, generated=tuple(table.get("generated", [])))


@dataclass(frozen=True)
class Target:
    """What a link points at: the repository (None for this one), the file's path in it, and the
    lines its anchor names."""

    repo: str | None
    path: str
    first: int | None = None
    last: int | None = None

    def anchor(self) -> str:
        if self.first is None:
            return ""
        return f"#L{self.first}" + (f"-L{self.last}" if self.last is not None else "")


@dataclass
class Tree:
    """A repository's tracked files (from git's index, so a sparse checkout still knows its
    absent files) and how to read one."""

    root: Path
    files: frozenset[str]
    # Files' bytes held in memory (a test's tree); any other is read from the repository.
    contents: dict[str, bytes] = field(default_factory=dict)
    directories: frozenset[str] = field(init=False)

    def __post_init__(self):
        directories = set()
        for name in self.files:
            parts = name.split("/")[:-1]
            for end in range(1, len(parts) + 1):
                directories.add("/".join(parts[:end]))
        self.directories = frozenset(directories)

    @staticmethod
    def of(root: Path) -> Tree:
        names = git(root, "ls-files", "-z").split("\0")
        return Tree(root=root, files=frozenset(name for name in names if name))

    def has(self, path: str) -> bool:
        path = path.rstrip("/")
        return path in self.files or path in self.directories

    def lines(self, path: str) -> int:
        """The file's line count, from the work tree, else from the index (a sparse checkout)."""
        local = self.root / path
        if path in self.contents:
            text = self.contents[path]
        else:
            text = local.read_bytes() if local.is_file() else git_bytes(self.root, "show", f":{path}")
        return text.count(b"\n") + (0 if text.endswith(b"\n") or not text else 1)


def github_url(slug: str, ref: str, target: Target, directory: bool) -> str:
    """GitHub's address of a target: `tree` for a directory, and `?plain=1` before a line anchor
    on a Markdown file, which GitHub otherwise shows rendered, without its lines."""
    kind = "tree" if directory or target.path.endswith("/") else "blob"
    plain = "?plain=1" if target.first is not None and target.path.endswith(".md") else ""
    return f"https://github.com/{slug}/{kind}/{ref}/{target.path.rstrip('/')}{plain}{target.anchor()}"


# What git says about each repository, asked once per process (a test fills them in itself).
TREES: dict[Path, Tree] = {}
ORIGINS: dict[Path, tuple[str, str]] = {}


def tracked(root: Path) -> Tree:
    """The repository's tracked files, read once per build."""
    if root not in TREES:
        TREES[root] = Tree.of(root)
    return TREES[root]


def git_bytes(root: Path, *args: str) -> bytes:
    return subprocess.run(["git", *args], cwd=root, check=True, capture_output=True).stdout


def git(root: Path, *args: str) -> str:
    return git_bytes(root, *args).decode("utf-8").strip()


def slug_of(remote: str) -> str:
    """`owner/repo` of a GitHub remote address, https or ssh."""
    found = re.match(r"(?:https://github\.com/|git@github\.com:|ssh://git@github\.com/)([\w.-]+/[\w.-]+?)(?:\.git)?/?$", remote)
    if not found:
        raise ValueError(f"source_links: origin {remote!r} is not a GitHub repository")
    return found.group(1)


def origin(root: Path) -> tuple[str, str]:
    """This repository's GitHub slug and the commit being built."""
    if root not in ORIGINS:
        ORIGINS[root] = (slug_of(git(root, "remote", "get-url", "origin")), git(root, "rev-parse", "HEAD"))
    return ORIGINS[root]


# ---- The pages' text ------------------------------------------------------------------------


@dataclass(frozen=True)
class Span:
    """A code span on one line: where it starts and ends, and its text."""

    line: int
    start: int
    end: int
    text: str


def prose_lines(text: str):
    """Each line outside front matter and fenced code blocks, with its number."""
    lines = text.split("\n")
    fence = None
    start = 0
    if lines and lines[0].strip() == "---":
        for number in range(1, len(lines)):
            if lines[number].strip() in ("---", "..."):
                start = number + 1
                break
    for number in range(start, len(lines)):
        line = lines[number]
        found = FENCE.match(line)
        if fence is None and found:
            fence = found.group("mark")
            continue
        if fence is not None:
            if found and found.group("mark")[0] == fence[0] and len(found.group("mark")) >= len(fence) and not line.strip()[len(found.group("mark")):].strip():
                fence = None
            continue
        yield number, line


def linked_ranges(line: str) -> list[tuple[int, int]]:
    return [found.span() for pattern in (INLINE_LINK, REFERENCE_LINK) for found in pattern.finditer(line)]


def free_spans(text: str):
    """Each code span in prose that is not already inside a link."""
    for number, line in prose_lines(text):
        if TITLE_LINE.match(line) or DEFINITION.match(line):
            continue
        ranges = linked_ranges(line)
        for found in CODE_SPAN.finditer(line):
            if any(start <= found.start() and found.end() <= end for start, end in ranges):
                continue
            yield Span(number, found.start(), found.end(), found.group("text").strip())


def links(text: str):
    """Each inline link's target in prose, with its line number."""
    for number, line in prose_lines(text):
        for found in INLINE_LINK.finditer(line):
            if not found.group(0).startswith("!"):
                yield number, found.group("target")


# ---- Mentions and targets ---------------------------------------------------------------------


@dataclass
class Site:
    """One site: its repository, its docs directory, its options and its trees."""

    tree: Tree
    docs: str
    options: Options
    other_trees: dict[str, Tree | None] = field(default_factory=dict)

    def other_tree(self, other: Other) -> Tree | None:
        if other.repo not in self.other_trees:
            checkout = Path(other.checkout) if other.checkout else None
            ok = checkout is not None and (checkout / ".git").exists()
            self.other_trees[other.repo] = tracked(checkout.resolve()) if ok else None
        return self.other_trees[other.repo]

    def resolve(self, mention: str) -> Target | str | None:
        """The target a code span's text names, a reason it is refused, or None for no path."""
        found = MENTION.fullmatch(mention)
        if not found or "/" not in found.group("path").rstrip("/"):
            return None
        path, first, last = found.group("path"), found.group("first"), found.group("last")
        lines = (int(first) if first else None, int(last) if last else None)
        for other in self.options.others:
            if path.startswith(other.mention):
                rest = path[len(other.mention) :]
                if other.visibility == "private":
                    return f"{other.repo} is private"
                tree = self.other_tree(other)
                if tree is not None and not tree.has(rest):
                    return f"{other.repo} tracks no {rest}"
                return Target(other.repo, rest, *lines)
        if path.startswith(self.docs + "/"):
            return None
        hits = [root + path for root in self.options.roots if self.tree.has(root + path)]
        if len(hits) != 1:
            return f"{len(hits)} tracked files match" if hits else None
        return Target(None, hits[0], *lines)

    def href(self, page: str, target: Target) -> str:
        """The link a page writes for a target: relative in this repository, GitHub's address in
        another."""
        if target.repo is None:
            return "/" + target.path + target.anchor()
        other = next(other for other in self.options.others if other.repo == target.repo)
        tree = self.other_tree(other)
        directory = tree is not None and target.path.rstrip("/") in tree.directories
        return github_url(other.repo, other.ref, target, directory)

    def target_of(self, page: str, href: str) -> Target | None:
        """The source file a page's link points at, or None for a page, an anchor or a site
        elsewhere."""
        found = GITHUB.match(href)
        if found:
            first, last = found.group("first"), found.group("last")
            repo = found.group("slug")
            return Target(repo, found.group("path"), int(first) if first else None, int(last) if last else None)
        if re.match(r"^(?:[a-z][\w+.-]*:|//|#)", href):
            return None
        path, _, fragment = href.partition("#")
        if path.startswith("/"):
            resolved = posixpath.normpath(path[1:]) if path[1:] else "."
        else:
            resolved = posixpath.normpath(posixpath.join(posixpath.dirname(posixpath.join(self.docs, page)), path))
        if resolved.startswith("../") or resolved in ("..", ".") or resolved == self.docs or resolved.startswith(self.docs + "/"):
            return None
        lines = re.fullmatch(r"L(\d+)(?:-L(\d+))?", fragment)
        first, last = (int(lines.group(1)), int(lines.group(2)) if lines.group(2) else None) if lines else (None, None)
        return Target(None, resolved + ("/" if path.endswith("/") else ""), first, last)


# ---- The check and the rewrite ----------------------------------------------------------------


def verify(tree: Tree, target: Target, where: str) -> list[str]:
    """What is wrong with a target in a tree: an untracked path, a line past the file's end."""
    if not tree.has(target.path):
        return [f"{where}: no tracked file or directory {target.path}"]
    if target.first is None:
        return []
    if target.path.rstrip("/") not in tree.files:
        return [f"{where}: a line anchor on a directory"]
    count = tree.lines(target.path)
    found = [
        f"{where}: line {line} is past the file's {count} lines"
        for line in (target.first, target.last)
        if line is not None and not 1 <= line <= count
    ]
    if target.last is not None and target.last < target.first:
        found.append(f"{where}: the range ends before it starts")
    return found


def problems(site: Site, page: str, text: str) -> tuple[list[str], int, int]:
    """A page's broken source links and mentions, with the counts of those checked and of those
    left unchecked (another repository with no checkout here)."""
    found, checked, unchecked = [], 0, 0
    own = origin(site.tree.root)[0]
    for number, href in links(text):
        target = site.target_of(page, href)
        if target is None:
            continue
        where = f"{site.docs}/{page}:{number + 1}: {href}"
        tree = site.tree
        if target.repo is not None and target.repo != own:
            other = next((other for other in site.options.others if other.repo == target.repo), None)
            if other is None:
                continue
            if other.visibility == "private":
                found.append(f"{where}: {other.repo} is private, so a reader of this site cannot open it")
                continue
            tree = site.other_tree(other)
            if tree is None:
                unchecked += 1
                continue
        checked += 1
        found += verify(tree, target, where)
    # A code span the build links (a Markdown file, or a mention left unlinked) holds its lines.
    for span in free_spans(text):
        target = site.resolve(span.text)
        if isinstance(target, Target) and target.repo is None and target.first is not None:
            checked += 1
            found += verify(site.tree, target, f"{site.docs}/{page}:{span.line + 1}: `{span.text}`")
    return found, checked, unchecked


def generated_lines(text: str) -> set[int]:
    """The lines a generator writes: those between `<!-- <name>:<part> begin -->` and its end
    marker, and every line of a page that says `<!-- generated: … -->`."""
    lines = text.split("\n")
    if any(GENERATED_PAGE.match(line) for line in lines):
        return set(range(len(lines)))
    found, start = set(), None
    for number, line in enumerate(lines):
        marker = GENERATED_REGION.match(line)
        if marker and marker.group("edge") == "begin":
            start = number
        elif marker and start is not None:
            found.update(range(start, number + 1))
            start = None
    return found


def rewrite(site: Site, page: str, text: str) -> tuple[str, int]:
    """The page with each free code-span mention of a tracked file turned into its link, outside
    the lines a generator writes (the build links those spans all the same)."""
    lines = text.split("\n")
    count = 0
    by_line: dict[int, list[Span]] = {}
    skipped = generated_lines(text)
    for span in free_spans(text):
        if span.line not in skipped:
            by_line.setdefault(span.line, []).append(span)
    for number, spans in by_line.items():
        line = lines[number]
        for span in reversed(spans):
            target = site.resolve(span.text)
            # Zensical validates every link to a Markdown file as a page, so a source Markdown
            # file stays a code span, which the build links.
            if not isinstance(target, Target) or (target.repo is None and target.path.endswith(".md")):
                continue
            original = line[span.start : span.end]
            line = f"{line[: span.start]}[{original}]({site.href(page, target)}){line[span.end :]}"
            count += 1
        lines[number] = line
    return "\n".join(lines), count


def load_site(root: Path, name: str) -> Site:
    config = tomllib.loads((root / "zensical.toml").read_text(encoding="utf-8"))
    project = config["project"]
    options = Options.parse(project.get("markdown_extensions", {}).get(name, {}))
    return Site(tree=tracked(root), docs=project.get("docs_dir", "docs"), options=options)


def pages(root: Path, site: Site):
    for path in sorted((root / site.docs).rglob("*.md")):
        yield path, path.relative_to(root / site.docs).as_posix()


STAMP = "source-links.stamp"


def stamp(root: Path) -> None:
    """Writes the build's link inputs (the origin, the commit, this file's text) to the file
    zensical.toml's `watch` names `source-links.stamp`, rewriting it only when they change:
    Zensical keeps each rendered page until a watched file's time changes, so a new commit renders
    every page with its own links, and an unchanged one renders none again."""
    config = tomllib.loads((root / "zensical.toml").read_text(encoding="utf-8"))
    watched = [name for name in config["project"].get("watch", []) if name.endswith(STAMP)]
    if len(watched) != 1:
        raise SystemExit(f"source_links: zensical.toml's watch must name one {STAMP}, the links' stamp")
    path = root / watched[0]
    slug, commit = origin(root)
    digest = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    text = f"{slug} {commit} {digest}\n"
    if not path.is_file() or path.read_text(encoding="utf-8") != text:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="")


def main(argv: list[str]) -> int:
    if len(argv) < 2 or argv[1] not in ("check", "rewrite", "build") or (argv[1] != "build" and len(argv) != 2):
        print(
            "usage: python -m <module> check | rewrite | build <zensical build's options> "
            "(from the repository's root)",
            file=sys.stderr,
        )
        return 2
    if argv[1] == "build":
        # Zensical's own command, in this process, whose import path holds the repository's
        # root (python -m), so zensical.toml can name this module as a Markdown extension.
        from zensical.main import cli  # noqa: PLC0415

        stamp(Path.cwd())
        return cli.main(args=["build", *argv[2:]], prog_name="zensical", standalone_mode=False) or 0
    root = Path.cwd()
    site = load_site(root, __spec__.name if __spec__ else "source_links")
    if argv[1] == "rewrite":
        total = 0
        for path, page in pages(root, site):
            if page in site.options.generated:
                continue
            text = path.read_text(encoding="utf-8")
            new, count = rewrite(site, page, text)
            if count:
                path.write_text(new, encoding="utf-8", newline="")
                total += count
        print(f"source_links: {total} mention(s) linked")
        return 0
    found, checked, unchecked = [], 0, 0
    for path, page in pages(root, site):
        more, more_checked, more_unchecked = problems(site, page, path.read_text(encoding="utf-8"))
        found += more
        checked += more_checked
        unchecked += more_unchecked
    for line in found:
        print(line, file=sys.stderr)
    note = f", {unchecked} into another repository with no checkout here left unchecked" if unchecked else ""
    if found:
        print(f"source_links: {len(found)} broken source link(s) of {checked}{note}", file=sys.stderr)
        return 1
    print(f"source_links: {checked} source link(s) hold{note}")
    return 0


# ---- The build's extension ----------------------------------------------------------------------


class SourceLinks(Treeprocessor):
    """Turns each link that leaves the docs directory into the GitHub address of its file at the
    commit being built."""

    def __init__(self, md, options: Options):
        super().__init__(md)
        self.options = options

    def run(self, root: etree.Element) -> None:
        from zensical.extensions.context import ContextPreprocessor  # noqa: PLC0415

        context = ContextPreprocessor.from_markdown(self.md)
        if context is None:
            return
        repository = Path(context.config.get("root_dir") or ".").resolve()
        docs = Path(context.config.get("docs_dir", "docs"))
        docs = (docs if docs.is_absolute() else repository / docs).resolve().relative_to(repository).as_posix()
        # The build reads no other repository's checkout: its links depend on this commit alone,
        # and the check holds them to the other checkout where one is present.
        others: dict[str, Tree | None] = {other.repo: None for other in self.options.others}
        site = Site(tree=tracked(repository), docs=docs, options=self.options, other_trees=others)
        slug, commit = origin(repository)
        # A link out of the docs directory to this repository's file.
        for element in root.iter("a"):
            target = site.target_of(context.page.path, element.get("href") or "")
            if target is not None and target.repo is None:
                element.set("href", github_url(slug, commit, target, target.path.rstrip("/") in site.tree.directories))
        # A code span naming a tracked file, outside a link and a code block.
        parents = {child: parent for parent in root.iter() for child in parent}
        for element in list(root.iter("code")):
            if self.inside(element, parents) or not element.text or len(element):
                continue
            target = site.resolve(self.text_of(element))
            if not isinstance(target, Target):
                continue
            if target.repo is None:
                href = github_url(slug, commit, target, target.path.rstrip("/") in site.tree.directories)
            else:
                href = site.href(context.page.path, target)
            parent = parents[element]
            link = etree.Element("a", {"href": href})
            link.tail, element.tail = element.tail, None
            parent.insert(list(parent).index(element), link)
            parent.remove(element)
            link.append(element)

    def text_of(self, element: etree.Element) -> str:
        """A code element's text: pymdownx.inlinehilite stores it escaped in the HTML stash and
        leaves a placeholder in the tree."""
        stashed = HTML_PLACEHOLDER_RE.fullmatch(element.text)
        if stashed is None:
            return element.text
        return html.unescape(str(self.md.htmlStash.rawHtmlBlocks[int(stashed.group(1))]))

    @staticmethod
    def inside(element: etree.Element, parents: dict) -> bool:
        """Whether the element is within a link or a preformatted block."""
        while element in parents:
            element = parents[element]
            if element.tag in ("a", "pre"):
                return True
        return False


class SourceLinksExtension(Extension):
    def __init__(self, **kwargs):
        self.config = {
            "roots": [[""], "Directories a short mention is found under, the root first"],
            "others": [[], "Other repositories: repo, ref, mention, visibility, checkout"],
            "generated": [[], "Pages a generator writes, which the rewrite leaves alone"],
        }
        super().__init__(**kwargs)

    def extendMarkdown(self, md) -> None:
        options = Options.parse({"roots": self.getConfig("roots"), "others": self.getConfig("others")})
        # After the inline patterns (20) have made the links, before the text is unescaped (0).
        md.treeprocessors.register(SourceLinks(md, options), "source_links", 5)


def makeExtension(**kwargs) -> SourceLinksExtension:
    return SourceLinksExtension(**kwargs)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
