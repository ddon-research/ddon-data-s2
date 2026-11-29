"""The source links' cases, one row per class: the page rewrite, the check, and the build's links.

Run from the repository's root:
    uv run --project tools/docs --locked python -m unittest tools.docs.test_source_links
"""

import unittest
from pathlib import Path

import markdown
from zensical.extensions.context import ContextExtension, Page

from tools.docs import source_links as links

ROOT = Path("fake-repository").resolve()
SLUG, COMMIT = "owner/this", "0123abcd"
OTHER = links.Other(repo="owner/data", ref="main", mention="data/", visibility="public")
PRIVATE = links.Other(repo="owner/secret", ref="main", mention="secret/", visibility="private")
FILES = {
    "crates/a/src/x.rs": b"one\ntwo\nthree\n",
    "specs/plan.md": b"# Plan\n\ntext\n",
    "src/Mt/MtObject.h": b"struct MtObject;\n",
    "tools/t.sh": b"echo\n",
}
OTHER_FILES = {"client/table.json": b"{}\n"}


def site(roots=("",)) -> links.Site:
    tree = links.Tree(root=ROOT, files=frozenset(FILES), contents=dict(FILES))
    links.TREES[ROOT] = tree
    links.ORIGINS[ROOT] = (SLUG, COMMIT)
    other = links.Tree(root=ROOT / "other", files=frozenset(OTHER_FILES), contents=dict(OTHER_FILES))
    options = links.Options(roots=roots, others=(OTHER, PRIVATE))
    return links.Site(tree=tree, docs="docs", options=options, other_trees={OTHER.repo: other, PRIVATE.repo: None})


class Rewrite(unittest.TestCase):
    CASES = [
        ("a file", "See `crates/a/src/x.rs`.", "See [`crates/a/src/x.rs`](/crates/a/src/x.rs)."),
        ("a line", "See `crates/a/src/x.rs:2`.", "See [`crates/a/src/x.rs:2`](/crates/a/src/x.rs#L2)."),
        ("a range", "`crates/a/src/x.rs:1-3`", "[`crates/a/src/x.rs:1-3`](/crates/a/src/x.rs#L1-L3)"),
        ("a directory", "`crates/a/`", "[`crates/a/`](/crates/a/)"),
        ("a short path under a root", "`Mt/MtObject.h`", "[`Mt/MtObject.h`](/src/Mt/MtObject.h)"),
        (
            "the other repository",
            "`data/client/table.json`",
            "[`data/client/table.json`](https://github.com/owner/data/blob/main/client/table.json)",
        ),
        ("a private repository", "`secret/notes.txt`", "`secret/notes.txt`"),
        ("a file the other repository lacks", "`data/client/none.json`", "`data/client/none.json`"),
        ("a missing target", "`crates/a/src/none.rs`", "`crates/a/src/none.rs`"),
        ("a code block", "```text\n`crates/a/src/x.rs`\n```", "```text\n`crates/a/src/x.rs`\n```"),
        ("already a link", "[`crates/a/src/x.rs`](/crates/a/src/x.rs#L1)", "[`crates/a/src/x.rs`](/crates/a/src/x.rs#L1)"),
        ("a Markdown file stays a span", "`specs/plan.md`", "`specs/plan.md`"),
        ("a page of the site", "`docs/index.md`", "`docs/index.md`"),
        ("no slash", "`x.rs`", "`x.rs`"),
        ("a glob", "`crates/*/src`", "`crates/*/src`"),
        ("an admonition title", '!!! note "`crates/a/src/x.rs`"', '!!! note "`crates/a/src/x.rs`"'),
        ("two on a line", "`tools/t.sh` and `crates/a/`", "[`tools/t.sh`](/tools/t.sh) and [`crates/a/`](/crates/a/)"),
        (
            "a generated region",
            "<!-- data-model:generated begin -->\n`tools/t.sh`\n<!-- data-model:generated end -->\n`tools/t.sh`",
            "<!-- data-model:generated begin -->\n`tools/t.sh`\n<!-- data-model:generated end -->\n[`tools/t.sh`](/tools/t.sh)",
        ),
        ("a generated page", "<!-- generated: 2 enums -->\n`tools/t.sh`", "<!-- generated: 2 enums -->\n`tools/t.sh`"),
    ]

    def test_rewrite(self):
        for name, page, expected in self.CASES:
            with self.subTest(name):
                self.assertEqual(links.rewrite(site(("", "src/")), "reference/p.md", page)[0], expected)

    def test_an_ambiguous_short_path_stays_a_span(self):
        # `Mt/MtObject.h` under two roots names two files: no link is guessed.
        both = site(("", "src/"))
        both.tree = links.Tree(root=ROOT, files=frozenset([*FILES, "Mt/MtObject.h"]))
        self.assertEqual(links.rewrite(both, "p.md", "`Mt/MtObject.h`")[0], "`Mt/MtObject.h`")


class Check(unittest.TestCase):
    CASES = [
        ("a file", "[`x`](/crates/a/src/x.rs)", []),
        ("a relative link out of the docs", "[`x`](../../crates/a/src/x.rs#L3)", []),
        ("a line within", "[`x`](/crates/a/src/x.rs#L3)", []),
        ("a line past the end", "[`x`](/crates/a/src/x.rs#L4)", ["line 4 is past the file's 3 lines"]),
        ("a range past the end", "[`x`](/crates/a/src/x.rs#L2-L9)", ["line 9 is past the file's 3 lines"]),
        ("a reversed range", "[`x`](/crates/a/src/x.rs#L3-L2)", ["the range ends before it starts"]),
        ("a missing target", "[`x`](/crates/a/src/none.rs)", ["no tracked file or directory crates/a/src/none.rs"]),
        ("a line on a directory", "[`x`](/crates/a/#L1)", ["a line anchor on a directory"]),
        ("the other repository", "[`t`](https://github.com/owner/data/blob/main/client/table.json)", []),
        (
            "the other repository lacks it",
            "[`t`](https://github.com/owner/data/blob/main/client/none.json)",
            ["no tracked file or directory client/none.json"],
        ),
        (
            "a private repository",
            "[`n`](https://github.com/owner/secret/blob/main/notes.txt)",
            ["owner/secret is private"],
        ),
        ("this repository's address", "[`x`](https://github.com/owner/this/blob/abc/crates/a/src/x.rs#L9)", ["line 9"]),
        ("a page link", "[Home](../index.md)", []),
        ("a site elsewhere", "[e](https://example.org/a/b)", []),
        ("a span's line past the end", "`specs/plan.md:7`", ["line 7 is past the file's 3 lines"]),
        ("a code block", "```\n[`x`](/crates/a/src/none.rs)\n```", []),
    ]

    def test_check(self):
        for name, page, expected in self.CASES:
            with self.subTest(name):
                found = links.problems(site(), "reference/p.md", page)[0]
                self.assertEqual(len(found), len(expected), found)
                for line, message in zip(found, expected):
                    self.assertIn(message, line)

    def test_an_other_repository_with_no_checkout_is_counted_unchecked(self):
        bare = site()
        bare.other_trees[OTHER.repo] = None
        found, checked, unchecked = links.problems(bare, "p.md", "[`t`](https://github.com/owner/data/blob/main/x)")
        self.assertEqual((found, checked, unchecked), ([], 0, 1))


class Build(unittest.TestCase):
    BLOB = f"https://github.com/{SLUG}/blob/{COMMIT}"
    CASES = [
        ("a root link", "[`x`](/crates/a/src/x.rs#L2)", f'<a href="{BLOB}/crates/a/src/x.rs#L2"><code>x</code></a>'),
        ("a relative link", "[`x`](../../crates/a/src/x.rs)", f'<a href="{BLOB}/crates/a/src/x.rs"><code>x</code></a>'),
        (
            "a directory",
            "[`a`](/crates/a/)",
            f'<a href="https://github.com/{SLUG}/tree/{COMMIT}/crates/a"><code>a</code></a>',
        ),
        ("a page link", "[Home](../index.md)", '<a href="../index.md">Home</a>'),
        (
            "a Markdown file's span",
            "`specs/plan.md:2`",
            f'<a href="{BLOB}/specs/plan.md?plain=1#L2"><code>specs/plan.md:2</code></a>',
        ),
        (
            "the other repository's span",
            "`data/client/table.json`",
            '<a href="https://github.com/owner/data/blob/main/client/table.json"><code>data/client/table.json</code></a>',
        ),
        ("a missing target's span", "`crates/a/src/none.rs`", "<code>crates/a/src/none.rs</code>"),
        ("a private repository's span", "`secret/notes.txt`", "<code>secret/notes.txt</code>"),
        ("a span inside a link", "[`specs/plan.md`](https://example.org/)", '<a href="https://example.org/"><code>specs/plan.md</code></a>'),
    ]

    def render(self, text: str) -> str:
        the_site = site()
        page = Page(url="reference/p/", path="reference/p.md")
        context = ContextExtension(page=page, config={"root_dir": str(ROOT), "docs_dir": "docs"})
        extension = links.SourceLinksExtension(others=[vars(other) for other in the_site.options.others])
        return markdown.Markdown(extensions=[context, "pymdownx.inlinehilite", extension]).convert(text)

    def test_build(self):
        for name, page, expected in self.CASES:
            with self.subTest(name):
                self.assertIn(expected, self.render(page))

    def test_a_code_block_keeps_its_text(self):
        html = markdown.Markdown(extensions=["fenced_code"]).convert("```\n`crates/a/src/x.rs`\n```")
        self.assertNotIn("<a ", html)
        self.assertNotIn("<a ", self.render("    `crates/a/src/x.rs`\n"))


class Remote(unittest.TestCase):
    CASES = [
        ("https", "https://github.com/owner/repo.git", "owner/repo"),
        ("https without .git", "https://github.com/owner/repo", "owner/repo"),
        ("ssh", "git@github.com:owner/repo.git", "owner/repo"),
        ("ssh url", "ssh://git@github.com/owner/repo.git", "owner/repo"),
    ]

    def test_slug(self):
        for name, remote, expected in self.CASES:
            with self.subTest(name):
                self.assertEqual(links.slug_of(remote), expected)

    def test_a_remote_elsewhere_is_refused(self):
        with self.assertRaises(ValueError):
            links.slug_of("https://gitlab.com/owner/repo.git")


if __name__ == "__main__":
    unittest.main()
