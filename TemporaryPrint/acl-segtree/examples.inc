// 每题只需抄对应 namespace 内的代码。下标 1..n，a[0] = e()。
// counts 和 prefix 使用第 5 页的单点树二分。调试输出函数可以单独省略。
using ll = long long;

// ACL_EXAMPLE: seg_point_max
namespace point_max {
using S = ll;
S op(S a, S b) { return max(a, b); }
S e() { return LLONG_MIN; }
using Seg = segtree<S, op, e>;
// Seg seg(n); seg.set(p, x); ll ans = seg.prod(l, r);
}

// ACL_EXAMPLE: seg_max_subarray
namespace subarray {
struct S {
    ll sum, pre, suf, best;
    bool empty;
    bool operator==(const S&) const = default;
};
S e() { return {0, 0, 0, 0, true}; }
S leaf(ll x) { return {x, x, x, x, false}; }
S op(S a, S b) {
    if (a.empty) return b;
    if (b.empty) return a;
    return {a.sum + b.sum, max(a.pre, a.sum + b.pre), max(b.suf, b.sum + a.suf),
            max({a.best, b.best, a.suf + b.pre}), false};
}
using Seg = segtree<S, op, e>;
ostream& operator<<(ostream& o, S x) {
    return o << '{' << x.sum << ',' << x.pre << ',' << x.suf
             << ',' << x.best << ',' << x.empty << '}';
}
// seg.set(p, leaf(x)); ll ans = seg.prod(l, r).best;
}

// ACL_EXAMPLE: seg_kth_boundary
namespace counts {
using S = ll;
S op(S a, S b) { return a + b; }
S e() { return 0; }
using Seg = segtree<S, op, e>;
int kth(const Seg& seg, ll k) {
    if (k <= 0 || seg.all_prod() < k) return -1;
    return seg.max_right(1, [&](S cnt) { return cnt < k; }) + 1;
}
int rightmost(const Seg& seg, int l, ll k) {
    return seg.max_right(l, [&](S sum) { return sum <= k; });
}
int leftmost(const Seg& seg, int r, ll k) {
    return max<int>(1, seg.min_left(r, [&](S sum) { return sum <= k; }));
}
}

// ACL_EXAMPLE: seg_negative_prefix
namespace prefix {
struct S {
    ll sum, pre;
    bool empty;
    bool operator==(const S&) const = default;
};
S e() { return {0, 0, true}; }
S leaf(ll x) { return {x, x, false}; }
S op(S a, S b) {
    if (a.empty) return b;
    if (b.empty) return a;
    return {a.sum + b.sum, max(a.pre, a.sum + b.pre), false};
}
using Seg = segtree<S, op, e>;
int first(const Seg& seg, int l, int n, ll k) {
    int p = seg.max_right(l, [&](S x) { return x.empty || x.pre < k; }) + 1;
    return p > n ? -1 : p;
}
ostream& operator<<(ostream& o, S x) {
    return o << '{' << x.sum << ',' << x.pre << ',' << x.empty << '}';
}
}

// ACL_EXAMPLE: lazy_range_add_sum
namespace add_sum {
struct S {
    ll sum, len;
    bool operator==(const S&) const = default;
};
using F = ll;
S op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
S e() { return {0, 0}; }
S mapping(F f, S x) { return {x.sum + f * x.len, x.len}; }
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = lazy_segtree<S, op, e, F, mapping, composition, id>;
ostream& operator<<(ostream& o, S x) {
    return o << '{' << x.sum << ',' << x.len << '}';
}
// vector<S> a(n + 1, e()); for (int i = 1; i <= n; ++i) a[i] = {x[i], 1};
// Seg seg(a); seg.apply(l, r, v); ll ans = seg.prod(l, r).sum;
}

// ACL_EXAMPLE: lazy_min_weight
namespace min_weight {
const ll MOD = 998244353;
struct S {
    ll mn, weight;
    bool empty;
    bool operator==(const S&) const = default;
};
using F = ll;
S op(S a, S b) {
    if (a.empty) return b;
    if (b.empty) return a;
    if (a.mn != b.mn) return a.mn < b.mn ? a : b;
    return {a.mn, (a.weight + b.weight) % MOD, false};
}
S e() { return {0, 0, true}; }
S mapping(F f, S x) { if (!x.empty) x.mn += f; return x; }
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = lazy_segtree<S, op, e, F, mapping, composition, id>;
ostream& operator<<(ostream& o, S x) {
    return o << '{' << x.mn << ',' << x.weight << ',' << x.empty << '}';
}
// seg.set(i, {cost, weight, false}); seg.apply(l, r, delta); S ans = seg.prod(l, r);
}

// ACL_EXAMPLE: lazy_value_mode
namespace mode {
struct S {
    ll cnt, value;
    bool empty;
    bool operator==(const S&) const = default;
};
using F = ll;
S op(S a, S b) {
    if (a.empty) return b;
    if (b.empty) return a;
    if (a.cnt != b.cnt) return a.cnt > b.cnt ? a : b;
    return a.value < b.value ? a : b;
}
S e() { return {0, 0, true}; }
S mapping(F f, S x) { if (!x.empty) x.cnt += f; return x; }
F composition(F f, F g) { return f + g; }
F id() { return 0; }
using Seg = lazy_segtree<S, op, e, F, mapping, composition, id>;
ostream& operator<<(ostream& o, S x) {
    return o << '{' << x.cnt << ',' << x.value << ',' << x.empty << '}';
}
// seg.set(i, {0, value[i], false}); seg.apply(l, r, delta); S ans = seg.all_prod();
}

// ACL_EXAMPLE: lazy_affine_moments
namespace moments {
const ll MOD = 998244353;
struct S { ll s1, s2, s3, len; bool operator==(const S&) const = default; };
struct F { ll mul, add; bool operator==(const F&) const = default; };
S e() { return {}; }
S leaf(ll x) {
    x = (x % MOD + MOD) % MOD;
    return {x, x*x % MOD, (x*x % MOD) * x % MOD, 1};
}
S op(S x, S y) {
    return {(x.s1+y.s1) % MOD, (x.s2+y.s2) % MOD, (x.s3+y.s3) % MOD, x.len+y.len};
}
S mapping(F f, S x) {
    ll m = f.mul, a = f.add, n = x.len % MOD;
    ll m2 = m*m % MOD, ma = m*a % MOD, a2 = a*a % MOD;
    ll s1 = (m*x.s1 + a*n) % MOD;
    ll s2 = (m2*x.s2 + 2*ma*x.s1 + a2*n) % MOD;
    ll s3 = ((m2*m % MOD)*x.s3 + 3*(m2*a % MOD)*x.s2
           + 3*(m*a2 % MOD)*x.s1 + (a2*a % MOD)*n) % MOD;
    return {s1, s2, s3, x.len};
}
F composition(F f, F g) { return {f.mul*g.mul % MOD, (f.mul*g.add+f.add) % MOD}; }
F id() { return {1, 0}; }
using Seg = lazy_segtree<S, op, e, F, mapping, composition, id>;
ostream& operator<<(ostream& o, S x) {
    return o << '{' << x.s1 << ',' << x.s2 << ',' << x.s3 << ',' << x.len << '}';
}
ostream& operator<<(ostream& o, F f) { return o << '{' << f.mul << ',' << f.add << '}'; }
// seg.set(i, leaf(x)); seg.apply(l, r, {m, a}); ll ans = seg.prod(l, r).s3;
}

// ACL_EXAMPLE: lazy_assign_add_stats
namespace stats {
struct S {
    ll sum, mn, mx;
    int mx_pos, left, len;
    bool operator==(const S&) const = default;
};
struct F { bool has_assign; ll assign, add; bool operator==(const F&) const = default; };
S e() { return {}; }
S op(S a, S b) {
    if (!a.len) return b;
    if (!b.len) return a;
    int pos = a.mx >= b.mx ? a.mx_pos : b.mx_pos;
    return {a.sum+b.sum, min(a.mn,b.mn), max(a.mx,b.mx), pos, a.left, a.len+b.len};
}
S mapping(F f, S x) {
    if (!x.len) return x;
    if (f.has_assign) {
        ll v = f.assign + f.add;
        return {v*x.len, v, v, x.left, x.left, x.len};
    }
    x.sum += f.add*x.len; x.mn += f.add; x.mx += f.add;
    return x;
}
F composition(F f, F g) {
    if (f.has_assign) return f;
    g.add += f.add;
    return g;
}
F id() { return {}; }
using Seg = lazy_segtree<S, op, e, F, mapping, composition, id>;
ostream& operator<<(ostream& o, S x) {
    return o << '{' << x.sum << ',' << x.mn << ',' << x.mx << ','
             << x.mx_pos << ',' << x.left << ',' << x.len << '}';
}
ostream& operator<<(ostream& o, F f) {
    return o << '{' << f.has_assign << ',' << f.assign << ',' << f.add << '}';
}
// seg.set(i, {x, x, x, i, i, 1}); int pos = seg.prod(l, r).mx_pos;
}
