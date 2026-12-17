# 2017 AtCoder Regular Contest 086

## D　Non-decreasing

[官方题面](https://atcoder.jp/contests/arc086/tasks/arc086_b?lang=en) · [本地英文题解第 8 页](题解.pdf#page=8) · [官方题解](https://img.atcoder.jp/arc086/editorial.pdf) · 正文 A2.1

每步把一个元素加到另一个元素上，要求至多 $2n$ 步把数组变成非降。操作预算容得下两遍扫描，先试着在一遍之内消掉正负混杂的情况。

拿绝对值最大的元素给所有异号项各加一次，至多 $n-1$ 步。非负时从左往右把前一项加到后一项，非正时反向操作，至多再用 $n-1$ 步。原题允许任意合法方案，因此无需证明步数最小。

复盘时可把输入换成全零、仅一个非零、正负极值绝对值相同，检查所选方向和中间值。这个例子也见 [Algo-Logic 的构造专题](https://algo-logic.info/how-to-think-cp/)。
