#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
inline int read()
{
    int x=0,f=1;
    char ch=(char)getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')
            f=-1;
        ch=(char)getchar();
    }
    while(ch>='0' && ch<='9')
        x=x*10+ch-'0',ch=(char)getchar();
    return x*f;
}
void write(int x)
{
    if(x<0)
        putchar('-'),x=-x;
    if(x>9)
        write(x/10);
    putchar((char)(x%10+'0'));
}
inline int gcd(int a,int b) {
    if (!b)return a;
    return gcd(b,a%b);
}
inline int add(int a,int b){return (a+b)%mod;}
inline int red(int a,int b){return (a-b+mod)%mod;}
inline int mul(int a,int b){return (a%mod)*(b%mod)%mod;}
inline int qpow(int a,int b) {
    a%=mod;
    int s=1;
    while (b) {
        if (b&1){s=mul(s,a);}
        a=mul(a,a);
        b>>=1;
    }
    return s;
}
constexpr int N=2e5+5;
struct edge{int ans,ned,size,val,l,r,r_mx,l_mn;};
struct fhq_treap {
    int root=0,sum=0;
    edge tree[N*2];
    void up(int x){
        tree[x].size=tree[tree[x].l].size+tree[tree[x].r].size+1;
        tree[x].ans=tree[tree[x].l].ans+tree[tree[x].r].ans+tree[x].val;
        tree[x].l_mn=tree[x].r_mx=0;
        if (tree[x].l) {
            tree[x].l_mn=min(tree[x].l_mn,tree[tree[x].l].l_mn);
            tree[x].l_mn=min(tree[x].l_mn,tree[tree[x].l].ans+tree[x].val);
            if (tree[x].r) {tree[x].r_mx=max(tree[x].r_mx,tree[tree[x].r].ans+tree[x].val+tree[tree[x].l].r_mx);}
            else {tree[x].r_mx=max(tree[x].r_mx,tree[x].val+tree[tree[x].l].r_mx);}
        }
        else {tree[x].l_mn=min(tree[x].l_mn,tree[x].val);}
        if (tree[x].r) {
            tree[x].r_mx=max(tree[x].r_mx,tree[tree[x].r].r_mx);
            tree[x].r_mx=max(tree[x].r_mx,tree[tree[x].r].ans+tree[x].val);
            if (tree[x].l) {tree[x].l_mn=min(tree[x].l_mn,tree[tree[x].l].ans+tree[x].val+tree[tree[x].r].l_mn);}
            else {tree[x].l_mn=min(tree[x].l_mn,tree[x].val+tree[tree[x].r].l_mn);}
        }
        else {tree[x].r_mx=max(tree[x].r_mx,tree[x].val);}
    }
    void split(int p,int size_,int &x,int &y){
        if(!p){
            x=y=0;
            return;
        }
        if(tree[tree[p].l].size<size_){
            x=p;
            split(tree[p].r,size_-tree[tree[p].l].size-1,tree[p].r,y);
        }
        else{
            y=p;
            split(tree[p].l,size_,x,tree[p].l);
        }
        up(p);
    }
    int merge(int x,int y){
        if(!x||!y)return x+y;
        if(tree[x].ned<tree[y].ned){
            tree[x].r=merge(tree[x].r,y);
            up(x);
            return x;
        }
        else{
            tree[y].l=merge(x,tree[y].l);
            up(y);
            return y;
        }
    }
    int newnode(int val) {
        tree[++sum]={val,rand(),1,val,0,0,max(0ll,val),min(0ll,val)};
        return sum;
    }
}treap;
int n;
inline void solve() {
    n=read();
    for (int i=1;i<=n;i++) {
        int l,r;
        l=read(),r=read();
        if (l==r) {
            putchar('0');
            putchar('\n');
            int x,y;
            treap.split(treap.root,l,x,y);
            treap.root=treap.merge(treap.merge(x,treap.newnode(1)),treap.merge(treap.newnode(-1),y));
            continue;
        }
        int x,y,z;
        treap.split(treap.root,r,y,z);
        treap.split(y,l,x,y);
        write(2*(-treap.tree[y].l_mn+treap.tree[y].r_mx));
        putchar('\n');
        treap.root=treap.merge(treap.merge(treap.merge(x,treap.newnode(1)),treap.merge(y,treap.newnode(-1))),z);
    }
}
signed main() {
    srand(time(0));
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}