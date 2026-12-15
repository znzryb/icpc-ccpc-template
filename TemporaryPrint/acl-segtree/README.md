# ACL 线段树补印页

在本目录运行 `./build.sh`，生成两份页码相同的 A4 文档。打印用黑白版，保留白底、黑字、行号星标和代码左边线。两份都用 XeLaTeX 和 minted 各编译两遍，等宽字体优先选 JetBrains Mono NL，也可用 DejaVu Sans Mono。

- 黑白打印版 `out/acl_segtree_temporary_print_bw.pdf`
- 彩色阅读版 `out/acl_segtree_temporary_print.pdf`

| 页码 | 用法 |
|---|---|
| 1 | 查看两棵树的实际打印结果。Lazy 的 `d` 已包含本层标记，`now` 还计入祖先标记，`lz` 是尚未下传的标记。 |
| 2 | 单点修改与区间最大值。只抄主体时去掉星标行内的 `check(...);` 和第 26 至 45 行。 |
| 3–4 | Lazy 主体、类内检查、树形输出和区间仿射求和。只抄主体时去掉第 3 页星标行内的 `check(...);`，页末补 `};`。 |
| 5 | 按方向选抄 `max_right` 或 `min_left`。单点树删掉星标行内的 `down` 和 `push` 调用，补上成员函数的 `const`。 |

## 代码与校验

[演示程序](acl-tree-debug.cpp) 已开启 `LOCAL`。直接运行即可在标准错误流看到两棵树。自定义节点 `S` 需要支持 `==` 才能运行类内断言，打印时为 `S` 和 `F` 提供 `operator<<`。断言只检验操作实际涉及的值，关闭 `LOCAL` 后不再做这些调试检查。

```bash
g++ -std=gnu++20 -O2 acl-tree-debug.cpp -o /tmp/acl-tree-demo
/tmp/acl-tree-demo 2>&1 | diff -u debug-output.txt -
```

两版从同一份 [fragment.tex](fragment.tex) 排印演示程序、[输出样例](debug-output.txt) 和 [树上二分](search.inc)。修改源码行数后同步检查取行范围、星标和第 3、4 页的分界。若修改演示用例，重新核对输出样例。

## 适用范围

区间采用闭区间。合并需满足结合律并有双侧单位元。Lazy 需要能在节点上直接计算更新并按先旧后新的顺序合成标记。若更新依赖长度或位置，将它们保存在节点中。需要条件下钻的 Segment Tree Beats、动态开点或可持久化题目需另选结构。

本目录维护独立的手抄版，不参与主模板编译。原有 9 个配置示例见 [单点树 4 例](../../atcoder-template/acl_segtree.tex) 和 [Lazy 树 5 例](../../atcoder-template/acl_lazysegtree.tex)。
