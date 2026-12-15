#!/usr/bin/env bash
# 两个版本都使用仓库统一的 XeLaTeX 双遍编译与日志检查。
set -euo pipefail
cd "$(dirname "$0")"
for suffix in '' _bw; do
    bash ../../script/build.sh "acl_segtree_temporary_print$suffix"
done
