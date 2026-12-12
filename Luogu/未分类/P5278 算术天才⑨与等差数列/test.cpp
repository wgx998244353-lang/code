#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;

inline int gcd(int a, int b) {
    if (!b) return a;
    return gcd(b, a % b);
}

inline int read(){
    int x = 0, f = 1;
    char ch = char(getchar());
    while(ch < '0' || ch > '9') {
        if(ch == '-') f = -1;
        ch = char(getchar());
    }
    while(ch >= '0' && ch <= '9')
        x = x * 10 + ch - '0', ch = char(getchar());
    return x * f;
}

const int N = 3e5 + 5;
int n, m, a[N], idx, R[N];
struct node{int l,r,ans_max,ans_min,ans_gcd;};
struct segtree_1 {
    node tree[N<<2];
    inline node up(node l,node r) {
        node p={l.l,r.r,0,0,0};
        p.ans_max=max(l.ans_max,r.ans_max);
        p.ans_min=min(l.ans_min,r.ans_min);
        return p;
    }
    inline void build(int p,int l,int r,int op) {
        tree[p].l=l;tree[p].r=r;
        if (l==r) {
            if (op==1)tree[p].ans_max=tree[p].ans_min=a[l];
            else tree[p].ans_min=R[l];
            return;
        }
        int mid=(l+r)>>1;
        build(p<<1,l,mid,op);
        build(p<<1|1,mid+1,r,op);
        tree[p]=up(tree[p<<1],tree[p<<1|1]);
    }
    inline void modify(int p,int x,int op) {
        if (tree[p].l==tree[p].r) {
            if (op==1)tree[p].ans_max=tree[p].ans_min=a[x];
            else tree[p].ans_min=R[x];
            return;
        }
        if (x<=tree[p<<1].r)modify(p<<1,x,op);
        else modify(p<<1|1,x,op);
        tree[p]=up(tree[p<<1],tree[p<<1|1]);
    }
    inline node query(int p,int l,int r) {
        if (l<=tree[p].l&&tree[p].r<=r) {return tree[p];}
        if (l<=tree[p<<1].r&&tree[p<<1|1].l<=r)return up(query(p<<1,l,r),query(p<<1|1,l,r));
        else if (l<=tree[p<<1].r)return query(p<<1,l,r);
        return query(p<<1|1,l,r);
    }
}seg_1,seg_2;
struct segtree_2 {
    node tree[N<<2];
    inline node up(node l,node r) {
        node p={l.l,r.r,0,0,0};
        p.ans_gcd=gcd(l.ans_gcd,r.ans_gcd);
        return p;
    }
    inline void build(int p,int l,int r) {
        tree[p].l=l;tree[p].r=r;
        if (l==r) {
            tree[p].ans_gcd=abs(a[l+1]-a[l]);
            return;
        }
        int mid=(l+r)>>1;
        build(p<<1,l,mid);
        build(p<<1|1,mid+1,r);
        tree[p]=up(tree[p<<1],tree[p<<1|1]);
    }
    inline void modify(int p,int x) {
        if (tree[p].l==tree[p].r) {
            tree[p].ans_gcd=abs(a[x+1]-a[x]);
            return;
        }
        if (x<=tree[p<<1].r)modify(p<<1,x);
        else modify(p<<1|1,x);
        tree[p]=up(tree[p<<1],tree[p<<1|1]);
    }
    inline node query(int p,int l,int r) {
        if (l<=tree[p].l&&tree[p].r<=r) {return tree[p];}
        if (l<=tree[p<<1].r&&tree[p<<1|1].l<=r)return up(query(p<<1,l,r),query(p<<1|1,l,r));
        else if (l<=tree[p<<1].r)return query(p<<1,l,r);
        return query(p<<1|1,l,r);
    }
}seg_3;
map<int, int> mp;
set<int> st[N << 1];

inline void solve() {
    n = read(); m = read();
    for (int i = 1; i <= n; i++) {
        a[i] = read();
        if (!mp.count(a[i])) mp[a[i]] = ++idx;
        st[mp[a[i]]].insert(i);
    }
    for (int i = 1; i <= n; i++) {
        int id = mp[a[i]];
        auto it = st[id].upper_bound(i);
        if (it != st[id].end()) R[i] = *it;
        else R[i] = n + 1;
    }
    seg_2.build(1, 1, n, 0);
    seg_1.build(1, 1, n, 1);
    if (n != 1) seg_3.build(1, 1, n - 1);

    int sum = 0;
    for (int i = 1; i <= m; i++) {
        int op, x, y, l, r, k;
        op = read();
        if (op == 1) {
            x = read(); y = read();
            x ^= sum; y ^= sum;
            if (a[x] == y) continue;

            // 1. 处理旧值
            int id_old = mp[a[x]];
            auto it = st[id_old].find(x);
            if (it != st[id_old].begin()) {
                auto it_prev = prev(it);
                auto it_next = next(it);
                if (it_next != st[id_old].end()) R[*it_prev] = *it_next;
                else R[*it_prev] = n + 1;
                seg_2.modify(1, *it_prev, 0);
            }
            st[id_old].erase(it);

            // 2. 处理新值
            if (!mp.count(y)) mp[y] = ++idx;
            int id_new = mp[y];

            auto it_next = st[id_new].upper_bound(x);
            if (it_next != st[id_new].end()) R[x] = *it_next;
            else R[x] = n + 1;

            if (it_next != st[id_new].begin()) {
                auto it_prev = prev(it_next);
                R[*it_prev] = x;
                seg_2.modify(1, *it_prev, 0);
            }

            st[id_new].insert(x);
            seg_2.modify(1, x, 0);

            // 3. 更新数组与线段树
            a[x] = y;
            seg_1.modify(1, x, 1);
            if (x != n) seg_3.modify(1, x);
            if (x != 1) seg_3.modify(1, x - 1);
        }
        else {
            l = read(); r = read(); k = read();
            l ^= sum; r ^= sum; k ^= sum;
            if (l == r) {
                printf("Yes\n");
                sum++;
                continue;
            }
            node ans_1 = seg_1.query(1, l, r);

            if (k == 0) {
                if (ans_1.ans_max == ans_1.ans_min) {
                    printf("Yes\n");
                    sum++;
                } else {
                    printf("No\n");
                }
                continue;
            }

            if ((r - l) * k != (ans_1.ans_max - ans_1.ans_min)) {
                printf("No\n");
                continue;
            }
            node ans_2 = seg_2.query(1, l, r);
            if (ans_2.ans_min <= r) {
                printf("No\n");
                continue;
            }
            node ans_3 = seg_3.query(1, l, r - 1);
            if (ans_3.ans_gcd != k) {
                printf("No\n");
                continue;
            }
            printf("Yes\n");
            sum++;
        }
    }
}

signed main() {
    int T = 1;
    while (T--) { solve(); }
    return 0;
}