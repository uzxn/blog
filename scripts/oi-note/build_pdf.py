#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""把 make_tex.py 生成的 .tex 编译成 PDF。

在系统临时目录里跑两遍 xelatex（第一遍生成目录与交叉引用，第二遍收敛），
把 PDF 拷回输出目录，然后清掉临时目录。

依赖：Python 3.8+、TeX Live 的 xelatex

用法：
    python scripts/oi-note/build_pdf.py
    python scripts/oi-note/build_pdf.py --out-dir "E:\\我的坚果云"
    python scripts/oi-note/build_pdf.py --tex build/oi-note/oi-note.tex --keep-temp
"""

import argparse
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import NoReturn

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
DEFAULT_TEX = REPO / "build" / "oi-note" / "oi-note.tex"

ASSET_SUFFIXES = {".png", ".jpg", ".jpeg", ".pdf"}
LOG_TAIL_LINES = 30


def fail(msg: str) -> NoReturn:
    print("错误: " + msg, file=sys.stderr)
    raise SystemExit(1)


def run_xelatex(work: Path, tex_name: str, log_path: Path) -> None:
    """连跑两遍，失败时打印日志末尾。"""
    for attempt in (1, 2):
        result = subprocess.run(
            ["xelatex", "-interaction=nonstopmode", "-halt-on-error", tex_name],
            cwd=str(work),
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
        if result.returncode != 0:
            if log_path.is_file():
                print("----- xelatex 日志末尾 -----")
                print("\n".join(log_path.read_text(encoding="utf-8", errors="replace").splitlines()[-LOG_TAIL_LINES:]))
                print("---------------------------")
            fail("xelatex 第 %d 遍编译失败（退出码 %d）" % (attempt, result.returncode))


def report_warnings(log_path: Path) -> None:
    """顺带汇报可能影响排版的两类警告。"""
    if not log_path.is_file():
        return
    log_text = log_path.read_text(encoding="utf-8", errors="replace")
    overfull = log_text.count("Overfull \\hbox")
    missing = log_text.count("Missing character")
    if overfull or missing:
        print("提示: Overfull \\hbox %d 处，缺字 %d 处（需要排查可加 --keep-temp 查看日志）" % (overfull, missing))


def main() -> None:
    parser = argparse.ArgumentParser(description="编译 oi-note 的 LaTeX 为 PDF")
    parser.add_argument("--tex", default=str(DEFAULT_TEX), help="输入的 .tex")
    parser.add_argument("--out-dir", default=None, help="PDF 输出目录，默认与 .tex 同目录")
    parser.add_argument("--keep-temp", action="store_true", help="保留临时目录便于排查")
    args = parser.parse_args()

    if not shutil.which("xelatex"):
        fail("找不到 xelatex，请确认 TeX Live 已安装并加入 PATH")

    tex = Path(args.tex).resolve()
    if not tex.is_file():
        fail("找不到 %s，请先运行: python scripts/oi-note/make_tex.py" % tex)

    out_dir = Path(args.out_dir).resolve() if args.out_dir else tex.parent
    out_dir.mkdir(parents=True, exist_ok=True)

    work = Path(tempfile.mkdtemp(prefix="oi-note-"))
    try:
        shutil.copy2(tex, work / tex.name)
        # 图片等资源与 .tex 放在一起，保证相对路径可用
        for asset in tex.parent.iterdir():
            if asset.is_file() and asset.suffix.lower() in ASSET_SUFFIXES:
                if asset.name != tex.name:
                    shutil.copy2(asset, work / asset.name)

        log_path = work / (tex.stem + ".log")
        run_xelatex(work, tex.name, log_path)

        pdf = work / (tex.stem + ".pdf")
        if not pdf.is_file():
            fail("编译结束但没有生成 PDF")

        target = out_dir / pdf.name
        shutil.copy2(pdf, target)
        report_warnings(log_path)

        print("已生成: %s (%d KB)" % (target, round(target.stat().st_size / 1024)))
    finally:
        if args.keep_temp:
            print("临时目录保留在: %s" % work)
        else:
            shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
