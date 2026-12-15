    template<class G> int max_right(int l, G g) {  // bool g(S x)
        assert(g(e()));
        if (l == n) return n - 1;
        l += sz; down(l);
        S x = e();
        do {
            l >>= __builtin_ctz(l);
            S y = op(x, d[l]);
            if (!g(y)) {
                while (l < sz) {
                    push(l); l *= 2;
                    if (g(y = op(x, d[l]))) x = y, ++l;
                }
                return l - sz - 1;
            }
            x = y; ++l;
        } while ((l & -l) != l);
        return n - 1;
    }
    template<class G> int min_left(int r, G g) {   // bool g(S x)
        assert(g(e()));
        if (r < 0) return 0;
        r += sz; down(r);
        S x = e();
        for (;; --r) {
            while (r > 1 && (r & 1)) r >>= 1;
            S y = op(d[r], x);
            if (!g(y)) {
                while (r < sz) {
                    push(r); r = 2 * r + 1;
                    if (g(y = op(d[r], x))) x = y, --r;
                }
                return r - sz + 1;
            }
            if ((r & -r) == r) return 0;
            x = y;
        }
    }
