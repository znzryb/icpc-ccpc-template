// 两棵树可独立使用。定义 LOCAL 时，建树和修改会自动检查，debug(seg) 竖着打印全树。
// 比赛时去掉演示文件中的 #define LOCAL。若只抄精简版，省去类末的调试块和 check(...) 调用。
#include <bits/stdc++.h>
using namespace std;
#define LOCAL
#ifdef LOCAL
#define debug(x) (cerr << #x << ":" << (x) << '\n')
#else
#define debug(x) ((void)0)
#endif

// 单点修改
template<class S, S (*op)(S, S), S (*e)()>
struct segtree {
    int n, sz;
    vector<S> d;
    segtree(int m = 0) : n(m + 1), sz(bit_ceil((unsigned)n)), d(2*sz, e()) { check(1); }
    segtree(const vector<S>& a) : segtree((int)a.size() - 1) {
        for (int i = 0; i < n; ++i) { d[sz+i] = a[i]; check(sz+i); }
        for (int i = sz - 1; i; --i) pull(i);
    }
    void pull(int p) { d[p] = op(d[2 * p], d[2 * p + 1]); check(p); }
    void set(int p, S x) {
        d[p += sz] = x; check(p);
        while (p >>= 1) pull(p);
    }
    S get(int p) const { return d[p + sz]; }
    S all_prod() const { return d[1]; }
    S prod(int l, int r) const {
        if (l > r) return e();
        S a = e(), b = e();
        for (l += sz, r += sz + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) a = op(a, d[l++]);
            if (r & 1) b = op(d[--r], b);
        }
        return op(a, b);
    }
#ifdef LOCAL
    void check(int p) const {
        const S& x = d[p];
        assert(op(e(), x) == x && op(x, e()) == x);
    }
    void dump(ostream& o, int p, int l, int r, string s) const {
        o << '\n' << s << (p == 1 ? "" : p % 2 ? "`- " : "|- ")
          << '#' << p << " [" << l << ',' << r << "] d=" << d[p];
        if (l >= n) o << " PAD";
        if (l == r) return;
        if (p > 1) s += p % 2 ? "   " : "|  ";
        int m = (l + r) / 2;
        dump(o, 2*p, l, m, s); dump(o, 2*p+1, m+1, r, s);
    }
    friend ostream& operator<<(ostream& o, const segtree& t) {
        t.dump(o, 1, 0, t.sz-1, ""); return o;
    }
#else
    void check(int) const {}
#endif
};

// 区间修改
template<class S, S (*op)(S, S), S (*e)(),
         class F, S (*mapping)(F, S),
         F (*composition)(F, F), F (*id)()>
struct lazy_segtree {
    int n, sz = 1, lg = 0;
    vector<S> d;
    vector<F> lz;
    lazy_segtree(int m = 0) : n(m + 1) {
        while (sz < n) sz *= 2, ++lg;
        d.assign(2 * sz, e());
        lz.assign(sz, id()); check(1);
    }
    lazy_segtree(const vector<S>& a) : lazy_segtree((int)a.size() - 1) {
        for (int i = 0; i < n; ++i) { d[sz+i] = a[i]; check(sz+i); }
        for (int i = sz - 1; i; --i) pull(i);
    }
    void pull(int p) { d[p] = op(d[2 * p], d[2 * p + 1]); check(p); }
    void put(int p, F f) {
        d[p] = mapping(f, d[p]);
        if (p < sz) lz[p] = composition(f, lz[p]);
        check(p);
    }
    void push(int p) {
        F f = lz[p];
        if constexpr (requires { bool(f == id()); }) if (f == id()) return;
        put(2 * p, f); put(2 * p + 1, f);
        lz[p] = id();
    }
    void down(int p, int h = 0) {
        for (int i = lg; i > h; --i) push(p >> i);
    }
    void up(int p) { while (p >>= 1) pull(p); }
    void set(int p, S x) { down(p += sz); d[p] = x; check(p); up(p); }
    void apply(int p, F f) { down(p += sz); put(p, f); up(p); }
    S get(int p) const {
        S x = d[p += sz];
        while (p >>= 1) x = mapping(lz[p], x);
        return x;
    }
    S all_prod() const { return d[1]; }
    void open(int& l, int& r) {
        l += sz; r += sz + 1;
        down(l, __builtin_ctz(l)); down(r - 1, __builtin_ctz(r));
    }
    S prod(int l, int r) {
        if (l > r) return e();
        open(l, r);
        S a = e(), b = e();
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) a = op(a, d[l++]);
            if (r & 1) b = op(d[--r], b);
        }
        return op(a, b);
    }
    void apply(int l, int r, F f) {
        if (l > r) return;
        open(l, r);
        for (int a = l, b = r; a < b; a >>= 1, b >>= 1) {
            if (a & 1) put(a++, f);
            if (b & 1) put(--b, f);
        }
        for (int i = 1; i <= lg; ++i) {
            if (i > __builtin_ctz(l)) pull(l >> i);
            if (i > __builtin_ctz(r)) pull((r - 1) >> i);
        }
    }
#ifdef LOCAL
    void check(int p) const {
        const S& x = d[p];
        assert(op(e(), x) == x && op(x, e()) == x);
        assert(mapping(id(), x) == x);
        if (p < sz) assert(mapping(lz[p], op(d[2*p], d[2*p+1])) == x);
    }
    void dump(ostream& o, int p, int l, int r, string s, F f) const {
        S now = mapping(f, d[p]);
        o << '\n' << s << (p == 1 ? "" : p % 2 ? "`- " : "|- ")
          << '#' << p << " [" << l << ',' << r << "] d=" << d[p]
          << " now=" << now;
        if (p < sz) o << " lz=" << lz[p];
        if (l >= n) o << " PAD";
        if (l == r) return;
        if (p > 1) s += p % 2 ? "   " : "|  ";
        int m = (l + r) / 2;
        f = composition(f, lz[p]);
        assert(mapping(f, op(d[2*p], d[2*p+1])) == now);
        dump(o, 2*p, l, m, s, f); dump(o, 2*p+1, m+1, r, s, f);
    }
    friend ostream& operator<<(ostream& o, const lazy_segtree& t) {
        t.dump(o, 1, 0, t.sz-1, "", id()); return o;
    }
#else
    void check(int) const {}
#endif
};

namespace point {
using S = long long;
S op(S a, S b) { return max(a, b); }
S e() { return LLONG_MIN; }
using Seg = segtree<S, op, e>;
void run() {
    Seg seg(vector<S>{-4, -2, -7, -1});
    seg.set(2, 6);
    debug(seg);
}
}

namespace affine {
using ll = long long;
struct S {
    ll sum, len;
    bool operator==(const S&) const = default;
    friend ostream& operator<<(ostream& o, S x) {
        return o << "{sum=" << x.sum << ",len=" << x.len << '}';
    }
};
struct F {
    ll mul, add;
    bool operator==(const F&) const = default;
    friend ostream& operator<<(ostream& o, F f) {
        return o << "{mul=" << f.mul << ",add=" << f.add << '}';
    }
};
S op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
S e() { return {0, 0}; }
S mapping(F f, S x) { return {f.mul*x.sum + f.add*x.len, x.len}; }
F composition(F f, F g) { return {f.mul*g.mul, f.mul*g.add + f.add}; }
F id() { return {1, 0}; }
using Seg = lazy_segtree<S, op, e, F, mapping, composition, id>;
void run() {
    Seg seg(vector<S>{{1,1}, {2,1}, {3,1}, {4,1}});
    seg.apply(0, 1, {1, 3});
    seg.apply(0, 3, {2, 0});
    debug(seg);
}
}

signed main() {
    point::run();
    affine::run();
}
