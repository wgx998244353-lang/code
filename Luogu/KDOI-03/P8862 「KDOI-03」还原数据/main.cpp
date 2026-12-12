#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=998244353;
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
int n,q,a[N],t1,d[N];
struct edge{int op,l,r,s;}e[N];
struct node{int l,r,ans,tag;};
struct segtree {
    node tree[N*4];
    void up(int p) {
        tree[p].ans=min(tree[p*2].ans,tree[p*2+1].ans);
    }
    void add(int p,int val) {
        tree[p].ans+=val;
        tree[p].tag+=val;
    }
    void down(int p) {
        if (!tree[p].tag)return;
        add(p*2,tree[p].tag);
        add(p*2+1,tree[p].tag);
        tree[p].tag=0;
    }
    void build(int p,int l,int r) {
        tree[p].l=l;tree[p].r=r;
        tree[p].tag=0;
        if (l==r) {
            tree[p].ans=a[l];
            return;
        }
        int mid=(l+r)/2;
        build(p*2,l,mid);
        build(p*2+1,mid+1,r);
        up(p);
    }
    void modify(int p,int l,int r,int val) {
        if (l>r)return;
        if (l<=tree[p].l&&tree[p].r<=r) {
            add(p,val);
            return;
        }
        down(p);
        if (l<=tree[p*2].r) {modify(p*2,l,r,val);}
        if (tree[p*2+1].l<=r) {modify(p*2+1,l,r,val);}
        up(p);
    }
    int query(int p,int l,int r) {
        if (l>r)return 0;
        if (l<=tree[p].l&&tree[p].r<=r) {return tree[p].ans;}
        down(p);
        int ans_=1e18;
        if (l<=tree[p*2].r) {ans_=min(ans_,query(p*2,l,r));}
        if (tree[p*2+1].l<=r) {ans_=min(ans_,query(p*2+1,l,r));}
        return ans_;
    }
}seg;
inline void solve() {
    t1=0;
    cin>>n>>q;
    for (int i=1;i<=n;i++)cin>>a[i];
    for (int i=1;i<=q;i++) {
        cin>>e[i].op>>e[i].l>>e[i].r;
        if (e[i].op==1)cin>>e[i].s;
    }
    for (int i=1;i<=n;i++)cin>>a[i];
    seg.build(1,1,n);
    for (int i=q;i>=1;i--) {
        if (e[i].op==1)seg.modify(1,e[i].l,e[i].r,-e[i].s);
        else {
            t1++;
            d[t1]=seg.query(1,e[i].l,e[i].r);
        }
    }
    for (int i=t1;i>=1;i--)cout<<d[i]<<" ";
    cout<<endl;
}
/*
a[i]<l
r<a[i+1]
*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}