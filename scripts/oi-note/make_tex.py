#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""把 docs/posts/posts/oi-note.md 转成可用 XeLaTeX 编译的 .tex。

做四件事：
1. 展开 pymdownx.snippets 的引用（--8<-- "oi-note/xxx.cpp"），读取 snippets/oi-note/
2. 把一级标题转成 pandoc 的 title 元数据；把站内锚点链接绑定到 ASCII 标签
3. 调 pandoc 生成 LaTeX（ctexart + XeLaTeX + listings 代码块）
4. 后处理：删掉标题页与日期、图片居中并缩到 60% 页宽、目录页屏蔽页眉并单独占页

依赖：Python 3.8+、pandoc。编译 PDF 用同目录的 build_pdf.ps1（需要 TeX Live 的 xelatex）。

用法：
    python scripts/oi-note/make_tex.py
    python scripts/oi-note/make_tex.py --out D:\\tmp\\oi-note.tex --keep-temp
"""

import argparse
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import NoReturn

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
DEFAULT_MD = REPO / "docs" / "posts" / "posts" / "oi-note.md"
DEFAULT_OUT = REPO / "build" / "oi-note" / "oi-note.tex"
DEFAULT_SNIPPETS = REPO / "snippets" / "oi-note"
DEFAULT_HEADER = HERE / "header.tex"

IMAGE_WIDTH = r"0.6\linewidth"

# 站内链接：(链接文字, 目标标题文字)。标题或链接文字改名时，这里要同步修改。
SITE_LINKS = [
    ("Kruskal 算法求最小生成树", "最小生成树"),
    ("区间内不超过 k 的元素个数 / 离线二维数点", "离线二维数点 / 区间内不超过 k 的元素个数"),
]

TOC_HEADER_BLOCK = r"""\makeatletter
\let\oi@markboth\markboth
\let\oi@markright\markright
\def\markboth#1#2{}
\def\markright#1{}
\makeatother
\begingroup
\def\addvspace#1{\vskip .3em\relax}% 目录条目紧凑一些，尽量一页装下
\tableofcontents
\endgroup
\makeatletter
\let\markboth\oi@markboth
\let\markright\oi@markright
\makeatother
\newpage"""


def fail(msg: str) -> NoReturn:
    print("错误: " + msg, file=sys.stderr)
    raise SystemExit(1)


def expand_snippets(text, snippets_dir):
    """把 --8<-- "oi-note/x.cpp" 这类引用换成真实代码。"""
    pattern = re.compile(r'^--8<-- "oi-note/([^"]+)"$', re.M)

    def repl(m):
        path = snippets_dir / m.group(1)
        if not path.is_file():
            fail("缺少被引用的源码文件: " + str(path))
        return path.read_text(encoding="utf-8").replace("\r\n", "\n").rstrip("\n")

    return pattern.subn(repl, text)


def take_title(text):
    """取出一级标题，从正文移除（改由 pandoc 的 title 元数据承载）。"""
    m = re.search(r"^# (.+)$", text, re.M)
    if not m:
        fail("找不到一级标题（# ...），无法确定文档标题")
    return text[: m.start()] + text[m.end() :], m.group(1).strip()


def bind_site_links(text):
    """`[文字](#锚点)` 绑定到对应标题的 ASCII 标签，让 PDF 内部引用可跳转。"""
    for i, (link_text, heading) in enumerate(SITE_LINKS, start=1):
        anchor = "oi-ref-%d" % i
        text, n_link = re.subn(
            re.escape(link_text) + r"\]\(#[^)]*\)",
            link_text + "](#" + anchor + ")",
            text,
        )
        text, n_head = re.subn(
            r"^### " + re.escape(heading) + r"\s*$",
            "### " + heading + " {#" + anchor + "}",
            text,
            flags=re.M,
        )
        if n_link != 1 or n_head != 1:
            print("警告: 站内链接「%s」未能完整绑定（链接 %d 处，标题 %d 处），" "请检查 md 或修改 SITE_LINKS" % (link_text, n_link, n_head))

    pending = sorted(set(re.findall(r"\]\(#[^)]*\)", text)))
    unresolved = [item for item in pending if not item.startswith("](#oi-ref-")]
    if unresolved:
        print("警告: 以下站内链接没有绑定，PDF 中不会有跳转: " + ", ".join(unresolved))
    return text


def run_pandoc(md_path, tex_path, header, title, work_dir):
    args = [
        "pandoc",
        str(md_path),
        "-o",
        str(tex_path),
        "--standalone",
        "--toc",
        "--toc-depth=2",
        "-N",
        "--shift-heading-level-by=-1",
        "--listings",
        "-H",
        str(header),
        "-f",
        "markdown-implicit_figures",
        "-M",
        "title=" + title,
        "-V",
        "documentclass=ctexart",
        "-V",
        "classoption=fontset=windows",
        "-V",
        "fontsize=11pt",
        "-V",
        "geometry:a4paper",
        "-V",
        "geometry:margin=2.5cm",
        "-V",
        "colorlinks=true",
    ]
    result = subprocess.run(args, cwd=str(work_dir), capture_output=True, text=True, encoding="utf-8")
    if result.returncode != 0:
        print(result.stderr, file=sys.stderr)
        fail("pandoc 转换失败（退出码 %d）" % result.returncode)


def postprocess(tex):
    """标题页/图片/目录这三处 pandoc 模板做不到的调整。"""
    lines = tex.split("\n")

    # 1. 去掉标题页：pandoc 只要设了 title 就会 \maketitle
    hits = [i for i, line in enumerate(lines) if line.strip() == r"\maketitle"]
    if len(hits) != 1:
        fail(r"生成的 tex 里 \maketitle 数量异常: %d" % len(hits))
    del lines[hits[0]]
    lines = [line for line in lines if not line.startswith(r"\date{")]

    # 2. 图片独占一段，居中并缩到 60% 页宽
    images = []
    bounded = re.compile(r"\\pandocbounded\{\\includegraphics\[[^\]]*\]\{([^}]+)\}\}")
    plain = re.compile(r"^\s*\\includegraphics\[[^\]]*\]\{([^}]+)\}\s*$")
    for i, line in enumerate(lines):
        m = bounded.search(line) or plain.match(line)
        if not m:
            continue
        target = m.group(1)
        images.append(target)
        lines[i] = r"\begin{center}\includegraphics[width=" + IMAGE_WIDTH + "]{" + target + "}" r"\end{center}"

    # 3. 目录页不写页眉，目录后另起一页
    toc = [i for i, line in enumerate(lines) if line.strip() == r"\tableofcontents"]
    if len(toc) != 1:
        fail(r"生成的 tex 里 \tableofcontents 数量异常: %d" % len(toc))
    lines[toc[0] : toc[0] + 1] = TOC_HEADER_BLOCK.split("\n")

    return "\n".join(lines), images


def main():
    parser = argparse.ArgumentParser(description="oi-note.md -> LaTeX")
    parser.add_argument("--md", default=str(DEFAULT_MD), help="输入的 markdown")
    parser.add_argument("--out", default=str(DEFAULT_OUT), help="输出的 .tex")
    parser.add_argument("--header", default=str(DEFAULT_HEADER), help="版式 header.tex")
    parser.add_argument("--snippets", default=str(DEFAULT_SNIPPETS), help="代码片段目录")
    parser.add_argument("--keep-temp", action="store_true", help="保留临时目录便于排查")
    args = parser.parse_args()

    if not shutil.which("pandoc"):
        fail("找不到 pandoc，请先安装（https://pandoc.org/installing.html）并加入 PATH")

    md = Path(args.md).resolve()
    out = Path(args.out).resolve()
    header = Path(args.header).resolve()
    snippets = Path(args.snippets).resolve()

    for path, desc in ((md, "markdown"), (header, "header.tex")):
        if not path.is_file():
            fail("找不到%s: %s" % (desc, path))

    work = Path(tempfile.mkdtemp(prefix="oi-note-"))
    try:
        text = md.read_text(encoding="utf-8").replace("\r\n", "\n")
        text, n_snip = expand_snippets(text, snippets)
        text, title = take_title(text)
        text = bind_site_links(text)

        expanded = work / "expanded.md"
        expanded.write_text(text, encoding="utf-8", newline="\n")

        raw_tex = work / "raw.tex"
        run_pandoc(expanded, raw_tex, header, title, work)

        tex, images = postprocess(raw_tex.read_text(encoding="utf-8"))
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(tex, encoding="utf-8", newline="\n")

        # 图片拷到 .tex 旁边，让 .tex 能独立编译
        for image in images:
            src = (md.parent / image).resolve()
            if not src.is_file():
                fail("找不到图片: " + str(src))
            shutil.copy2(src, out.parent / Path(image).name)

        print("已展开代码片段 %d 处" % n_snip)
        print("已生成: " + str(out))
    finally:
        if args.keep_temp:
            print("临时目录保留在: " + str(work))
        else:
            shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
