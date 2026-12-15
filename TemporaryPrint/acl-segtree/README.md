# 临时打印页：ACL 线段树（segtree & lazy_segtree）

- 补印自：`atcoder-template/acl_segtree.tex`、`atcoder-template/acl_lazysegtree.tex`（由 `sections/09_data_structure.tex` 引入）
- 日期：2026-12-15
- 合并收录单点修改 `segtree`（70 行，无分支 `ctz` 二分 + 零 `op` 空建树）与区间修改 `lazy_segtree`（126 行，AoS 同缓存行 + 只读 `get` + `id()` 自动短路 + 整型上拉早停，修复旧精简版 `all` 宏冲突 / 缺单点 `apply(p, f)` / `get` 负值钳位问题），复用了 `acl_segtree.tex` 与 `acl_lazysegtree.tex` 中的全部 9 个双栏示例，并附适用边界、限制、接口避坑与 `max_right` / `min_left` 速查说明。
- 编译：`./build.sh`，成品位于 `out/acl_segtree_temporary_print.pdf`。
