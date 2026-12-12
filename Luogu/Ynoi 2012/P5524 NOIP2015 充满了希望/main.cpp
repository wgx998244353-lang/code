#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e6+5;
int n,m,q,x_[N],y_[N],val[N],op[N];
int ans[N];
struct node{int l,r,ans;};
struct segtree {
    node tree[N*4];
    inline void modify_(int p,int s) {tree[p].ans=s;}
    inline void down(int p) {
        if (tree[p].ans){
            modify_(p<<1,tree[p].ans);
            modify_(p<<1|1,tree[p].ans);
            tree[p].ans=0;
        }
    }
    inline void build(int p,int l,int r) {
        tree[p].l=l;tree[p].r=r;
        tree[p].ans=0;
        if (l==r){return;}
        int mid=(l+r)/2;
        build(p<<1,l,mid);
        build(p<<1|1,mid+1,r);
    }
    inline int query(int p,int x) {
        if (tree[p].l==tree[p].r) {return tree[p].ans;}
        down(p);
        if (x<=tree[p<<1].r)return query(p<<1,x);
        return query(p<<1|1,x);
    }
    inline void modify(int p,int l,int r,int s) {
        if (l<=tree[p].l&&tree[p].r<=r) {
            modify_(p,s);
            return;
        }
        down(p);
        if (l<=tree[p<<1].r)modify(p<<1,l,r,s);
        if (tree[p<<1|1].l<=r)modify(p<<1|1,l,r,s);
    }
}seg_1;
inline int lowbit(int x){return x&-x;}
struct bit {
    int tree[N];
    inline void modify(int x,int s) {
        while (x<=m) {
            tree[x]+=s;
            x+=lowbit(x);
        }
    }
    inline int query(int x) {
        int ans_=0;
        while (x) {
            ans_+=tree[x];
            x^=lowbit(x);
        }
        return ans_;
    }
}bit;
struct edge{int l,id;};
vector<edge> e[N];
inline int read()
{
    int x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')
            f=-1;
        ch=getchar();
    }
    while(ch>='0' && ch<='9')
        x=x*10+ch-'0',ch=getchar();
    return x*f;
}
void write(int x)
{
    if(x<0)
        putchar('-'),x=-x;
    if(x>9)
        write(x/10);
    putchar(x%10+'0');
    return;
}
inline void solve() {
    n=read();m=read();q=read();
    seg_1.build(1,1,n);
    for (int i=1;i<=m;i++) {
        int x,y,l,r;
        op[i]=read();
        if (op[i]==1) {
            x=read();y=read();
            int x_ans=seg_1.query(1,x),y_ans=seg_1.query(1,y);
            seg_1.modify(1,x,x,y_ans);
            seg_1.modify(1,y,y,x_ans);
        }
        else if (op[i]==2) {
            l=read();r=read();val[i]=read();
            seg_1.modify(1,l,r,i);
        }
        else {
            x_[i]=read();
            y_[i]=seg_1.query(1,x_[i]);
        }
    }
    for (int i=1;i<=q;i++) {
        int l,r;
        l=read();r=read();
        e[r].push_back(edge{l,i});
    }
    for (int i=1;i<=m;i++) {
        if (op[i]==3&&y_[i]!=0){bit.modify(y_[i],val[y_[i]]);}
        for (auto [l,id]:e[i]){ans[id]=bit.query(i)-bit.query(l-1);}
    }
    for (int i=1;i<=q;i++) {
        write(ans[i]);
        putchar('\n');
    }
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}