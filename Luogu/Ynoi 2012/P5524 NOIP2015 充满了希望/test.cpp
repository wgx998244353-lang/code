#include<bits/stdc++.h>
#define int long long
using namespace std;
const int M = 1e6 + 5;
int n, m, q, cnt, ans[M], num[M], tree[M];

struct Tree {
    int val, lazy;
} tr[M << 2];

struct Point {
    int pos, lim, val;
} po[M];

struct Asks {
    int pos, lim, id;
} ask[M];

static void build(int x,int lt,int rt) {
    tr[x].lazy = -1;
    tr[x].val = m + 1;
    if (lt == rt)
        return;
    int mid = (lt + rt) >> 1;
    build(x << 1, lt, mid);
    build(x << 1 | 1, mid + 1, rt);
}

void pushDown(int x) {
    if (tr[x].lazy == -1)
        return;
    tr[x << 1].val = tr[x << 1].lazy = tr[x].lazy;
    tr[x << 1 | 1].val = tr[x << 1 | 1].lazy = tr[x].lazy;
    tr[x].lazy = -1;
}

void cover(int x,int lt,int rt,int cl,int cr,int p) {
    if (lt > rt || cl > cr || lt > cr || rt < cl)
        return;
    if (lt >= cl && rt <= cr) {
        tr[x].lazy = tr[x].val = p;
        return;
    }
    pushDown(x);
    int mid = (lt + rt) >> 1;
    cover(x << 1, lt, mid, cl, cr, p);
    cover(x << 1 | 1, mid + 1, rt, cl, cr, p);
}

int getid(int x,int lt,int rt,int p) {
    if (lt == rt)
        return x;
    pushDown(x);
    int mid = (lt + rt) >> 1;
    if (p <= mid)
        return getid(x << 1, lt, mid, p);
    return getid(x << 1 | 1, mid + 1, rt, p);
}

void exchange(int x,int y) {
    int t1 = getid(1, 1, n, x), t2 = getid(1, 1, n, y);
    swap(tr[t1], tr[t2]);
}

int query(int x,int lt,int rt,int p) {
    if (lt == rt)
        return tr[x].val;
    pushDown(x);
    int mid = (lt + rt) >> 1;
    if (p <= mid)
        return query(x << 1, lt, mid, p);
    return query(x << 1 | 1, mid + 1, rt, p);
}

bool cmp(Asks x, Asks y) {
    return x.pos < y.pos;
}

int lowbit(int x) { return x & (-x); }

void update(int x,int p) {
    while (x <= m) {
        tree[x] += p;
        x += lowbit(x);
    }
}

int calc(int x) {
    int res = 0;
    while (x) {
        res += tree[x];
        x -= lowbit(x);
    }
    return res;
}

void solve() {
    cin >> n >> m >> q;
    build(1, 1, n);
    for (int i = 1; i <= m; i++) {
        int opt, l, r, x;
        cin >> opt;
        if (opt == 1) {
            cin >> l >> r;
            exchange(l, r);
        } else if (opt == 2) {
            cin >> l >> r >> x;
            cover(1, 1, n, l, r, i);
            num[i] = x;
        } else {
            cin >> x;
            int t = query(1, 1, n, x);
            po[++cnt] = {i, t, num[t]};
        }
    }
    for (int i = 1; i <= q; i++) {
        cin >> ask[i].lim >> ask[i].pos;
        ask[i].id = i;
    }
    sort(ask + 1, ask + q + 1, cmp);
    int now = 1;
    for (int i = 1; i <= q; i++) {
        for (; now <= cnt && po[now].pos <= ask[i].pos; now++)
            update(po[now].lim, po[now].val);
        ans[ask[i].id] = calc(m) - calc(ask[i].lim - 1);
    }
    for (int i = 1; i <= q; i++)
        cout << ans[i] << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int T = 1;
    //	cin>>T;
    while (T--)
        solve();
    return 0;
}
