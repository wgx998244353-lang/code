#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;

using u64 = unsigned long long;
using u128 = unsigned __int128;
static constexpr int NL = 16;     // 16 * 64 = 1024 bits
static constexpr int FB = 640;    // 640 fractional bits
static constexpr int SC = FB / 64;

struct Big {
    int s;                        // -1, 0, 1
    u64 a[NL];
};

Big zero_big() {
    Big c{};
    c.s = 0;
    return c;
}

int cmp_abs(const Big &A, const Big &B) {
    for (int i = NL - 1; i >= 0; i--) {
        if (A.a[i] != B.a[i]) return A.a[i] < B.a[i] ? -1 : 1;
    }
    return 0;
}

Big abs_big(const Big &A) {
    Big c = A;
    if (c.s) c.s = 1;
    return c;
}

Big neg_big(const Big &A) {
    Big c = A;
    c.s = -c.s;
    return c;
}

Big add_abs(const Big &A, const Big &B) {
    Big c{};
    c.s = 1;
    u128 carry = 0;
    for (int i = 0; i < NL; i++) {
        u128 cur = (u128)A.a[i] + B.a[i] + carry;
        c.a[i] = (u64)cur;
        carry = cur >> 64;
    }
    return c;
}

// require |A| >= |B|
Big sub_abs(const Big &A, const Big &B) {
    Big c{};
    c.s = 1;
    u64 borrow = 0;
    for (int i = 0; i < NL; i++) {
        u128 cur = (u128)A.a[i] - B.a[i] - borrow;
        c.a[i] = (u64)cur;
        borrow = (cur >> 64) ? 1 : 0;
    }
    return c;
}

Big add_big(const Big &A, const Big &B) {
    if (!A.s) return B;
    if (!B.s) return A;
    Big c;
    if (A.s == B.s) {
        c = add_abs(A, B);
        c.s = A.s;
    } else {
        int t = cmp_abs(A, B);
        if (!t) return zero_big();
        if (t > 0) {
            c = sub_abs(A, B);
            c.s = A.s;
        } else {
            c = sub_abs(B, A);
            c.s = B.s;
        }
    }
    return c;
}

Big sub_big(const Big &A, const Big &B) {
    return add_big(A, neg_big(B));
}

Big mul_big(const Big &A, const Big &B) {
    if (!A.s || !B.s) return zero_big();
    u64 p[2 * NL] = {};
    for (int i = 0; i < NL; i++) {
        u128 carry = 0;
        for (int j = 0; j < NL; j++) {
            u128 cur = (u128)A.a[i] * B.a[j] + p[i + j] + carry;
            p[i + j] = (u64)cur;
            carry = cur >> 64;
        }
        p[i + NL] = (u64)carry;
    }
    Big c{};
    c.s = A.s * B.s;
    for (int i = 0; i < NL; i++) c.a[i] = p[i + SC];
    bool all = true;
    for (int i = 0; i < NL; i++) if (c.a[i]) { all = false; break; }
    if (all) c.s = 0;
    return c;
}

long double to_ld(const Big &A) {
    long double r = 0;
    for (int i = NL - 1; i >= 0; i--)
        r = r * 18446744073709551616.0L + (long double)A.a[i];
    r = ldexpl(r, -FB);
    return A.s < 0 ? -r : r;
}

Big from_ll(int x) {
    Big c{};
    if (!x) return c;
    c.s = x < 0 ? -1 : 1;
    u64 v = x < 0 ? (u64)(-x) : (u64)x;
    c.a[SC] = v;
    return c;
}

Big from_ld(long double x) {
    Big c{};
    if (x == 0) return c;
    c.s = x < 0 ? -1 : 1;
    long double y = fabsl(x);
    int e;
    long double m = frexpl(y, &e);          // y = m * 2^e, 0.5 <= m < 1
    long double hm = m * 18446744073709551616.0L;
    if (hm >= 18446744073709551616.0L) hm = 18446744073709551615.0L;
    u64 hi = (u64)hm;
    int sh = e + (FB - 64);
    if (sh >= 0) {
        int l = sh / 64, b = sh % 64;
        if (l < NL) c.a[l] |= (b ? (hi << b) : hi);
        if (b && l + 1 < NL) c.a[l + 1] |= (hi >> (64 - b));
    } else {
        int r = -sh;
        if (r < 64) c.a[0] = hi >> r;
    }
    bool all = true;
    for (int i = 0; i < NL; i++) if (c.a[i]) { all = false; break; }
    if (all) c.s = 0;
    return c;
}

Big div_big(const Big &A, const Big &B) {
    if (!A.s) return zero_big();
    Big q = from_ld(to_ld(A) / to_ld(B));
    for (int it = 0; it < 8; it++) {
        Big r = sub_big(A, mul_big(q, B));
        long double dq = to_ld(r) / to_ld(B);
        if (fabsl(dq) == 0) break;
        q = add_big(q, from_ld(dq));
    }
    return q;
}

Big EPS;

int n;
Big a[55][55];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n + 1; j++) {
            int x;
            cin >> x;
            a[i][j] = from_ll(x);
        }

    int rank = 0;
    for (int col = 1; col <= n; col++) {
        int p = -1;
        Big mx = zero_big();
        for (int i = rank + 1; i <= n; i++) {
            Big v = abs_big(a[i][col]);
            if (cmp_abs(v, mx) > 0) {
                mx = v;
                p = i;
            }
        }
        if (p == -1 || cmp_abs(mx, EPS) < 0) continue;

        rank++;
        for (int j = 1; j <= n + 1; j++) swap(a[rank][j], a[p][j]);
        Big piv = a[rank][col];
        for (int j = 1; j <= n + 1; j++) a[rank][j] = div_big(a[rank][j], piv);

        for (int i = 1; i <= n; i++) {
            if (i == rank) continue;
            Big g = a[i][col];
            if (cmp_abs(abs_big(g), EPS) < 0) continue;
            for (int j = col; j <= n + 1; j++)
                a[i][j] = sub_big(a[i][j], mul_big(g, a[rank][j]));
        }
    }

    for (int i = rank + 1; i <= n; i++)
        if (cmp_abs(abs_big(a[i][n + 1]), EPS) > 0) {
            cout << -1 << endl;
            return;
        }

    if (rank < n) {
        cout << 0 << endl;
        return;
    }

    for (int i = 1; i <= n; i++) {
        long double out = to_ld(a[i][n + 1]);
        if (fabsl(out) < 0.0005L) out = 0;
        printf("x%d=%.2Lf\n", i, out);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    EPS = from_ld(1e-80L);

    int T = 1;
    while (T--) solve();
    return 0;
}



