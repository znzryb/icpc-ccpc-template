# ACL 线段树补印页

在本目录运行 `./build.sh`，生成两份页码相同的 8 页 A4 文档。两棵树的配置都从类定义下方开始。单独打印时，单点树选第 2 至 3 页，Lazy 树选第 4 至 7 页，需要树上二分时加印第 8 页。黑白版保留白底、黑字、行号星标和代码左边线。两份都用 XeLaTeX 和 minted 各编译两遍，等宽字体优先选 JetBrains Mono NL，也可用 DejaVu Sans Mono。

- 黑白打印版 `out/acl_segtree_temporary_print_bw.pdf`
- 彩色阅读版 `out/acl_segtree_temporary_print.pdf`

| 页码 | 用法 |
|---|---|
| 1 | 查看两棵树的实际打印结果。Lazy 的 `d` 已包含本层标记，`now` 还计入祖先标记，`lz` 是尚未下传的标记。 |
| 2 | 单点修改与区间最大值。只抄主体时去掉星标行内的 `check(...);` 和第 26 至 45 行。 |
| 3 | 单点树其余 3 例。最大子段和、第 k 个 1 与左右边界、含负数时找首个达标的前缀。 |
| 4–5 | Lazy 主体、类内检查、树形输出和区间仿射求和。只抄主体时去掉第 4 页星标行内的 `check(...);`，页末补 `};`。 |
| 6 | Lazy 区间加 3 例。区间求和、最小代价位置的权值和、权值线段树求最小众数。 |
| 7 | Lazy 复合标记 2 例。仿射更新维护一至三次幂和、赋值与加法维护和、最值及最左最大值位置。 |
| 8 | 按方向选抄 `max_right` 或 `min_left`。单点树删掉星标行内的 `down` 和 `push` 调用，补上成员函数的 `const`。 |

从 [常用示例](examples.inc) 中选一个 `namespace`，抄其中的配置，配上对应的树和 `using ll = long long;`。示例按 `1..n` 建树，`a[0] = e()`。`counts` 需要两个方向的树上二分，`prefix` 只需要 `max_right`。每个自定义节点和标记的打印顺序与字段声明一致，无需打印时可以略去 `operator<<`。

## 代码与校验

[演示程序](acl-tree-debug.cpp) 已开启 `LOCAL`。直接运行即可在标准错误流看到两棵树。自定义节点 `S` 需要支持 `==` 才能运行类内断言，打印时为 `S` 和 `F` 提供 `operator<<`。断言只检验操作实际涉及的值，关闭 `LOCAL` 后不再做这些调试检查。

```bash
g++ -std=gnu++20 -O2 acl-tree-debug.cpp -o /tmp/acl-tree-demo
/tmp/acl-tree-demo 2>&1 | diff -u debug-output.txt -
```

两版从同一份 [fragment.tex](fragment.tex) 排印演示程序、[输出样例](debug-output.txt)、[树上二分](search.inc) 和常用示例。修改源码行数后同步检查取行范围、星标和分页。若修改演示用例，重新核对输出样例。

## 适用范围

区间采用闭区间。合并需满足结合律并有双侧单位元。Lazy 需要能在节点上直接计算更新并按先旧后新的顺序合成标记。若更新依赖长度或位置，将它们保存在节点中。需要条件下钻的 Segment Tree Beats、动态开点或可持久化题目需另选结构。

本目录维护独立的手抄版，不参与主模板编译。9 个常用配置改编自 [单点树 4 例](../../atcoder-template/acl_segtree.tex) 和 [Lazy 树 5 例](../../atcoder-template/acl_lazysegtree.tex)，补上了类内断言和树形打印所需的运算符。第 5 页另含第 1 页仿射求和演示的完整配置。
