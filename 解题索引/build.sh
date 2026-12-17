#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p out
# macOS 用户安装的 OTF 也可以按文件名查找。
if [[ -d "$HOME/Library/Fonts" ]]; then
  export OSFONTDIR="$HOME/Library/Fonts:${OSFONTDIR:-}"
  export TEXINPUTS="$HOME/Library/Fonts:${TEXINPUTS:-}"
fi
# 独立编译，不加载主模板。第二遍解析页码和跳转。
for pass in 1 2; do
  if ! xelatex -no-shell-escape -halt-on-error -interaction=nonstopmode -file-line-error \
    -output-directory=out -jobname=解题索引 index.tex >out/build.log 2>&1; then
    tail -50 out/build.log
    exit 1
  fi
done
if grep -E 'Overfull|Missing character|Undefined control sequence|LaTeX Warning:|Package (hyperref|fontspec) Warning:' out/解题索引.log; then
  exit 1
fi
grep 'Output written' out/解题索引.log
