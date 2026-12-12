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
int n,a[N],f[N];
struct node {int ans,l,r,tag;};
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
        if (l==r){return;}
        int mid=(l+r)/2;
        build(p*2,l,mid);
        build(p*2+1,mid+1,r);
        up(p);
    }
    void modify(int p,int l,int r,int val) {
        if (l<=tree[p].l&&tree[p].r<=r) {
            add(p,val);
            return;
        }
        down(p);
        if (l<=tree[p*2].r)modify(p*2,l,r,val);
        if (tree[p*2+1].l<=r)modify(p*2+1,l,r,val);
        up(p);
    }
    int query(int p,int l,int r) {
        if (l<=tree[p].l&&tree[p].r<=r)return tree[p].ans;
        down(p);
        int ans_=1e18;
        if (l<=tree[p*2].r)ans_=min(ans_,query(p*2,l,r));
        if (tree[p*2+1].l<=r)ans_=min(ans_,query(p*2+1,l,r));
        return ans_;
    }
}seg;
stack<pair<int,pii>>stk_mx,stk_mn;
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++)cin>>a[i];
    seg.build(1,1,n);
    int mx=-1e18,mn=1e18;
    for (int i=1;i<=n;i++) {
        mx=max(mx,a[i]);
        mn=min(mn,a[i]);
        if (i==1) {
            f[1]=1e18;
            seg.modify(1,i+1,i+1,f[i]);
            continue;
        }
        int L=0;
        L=i;
        while (!stk_mn.empty()&&stk_mn.top().first>=a[i]) {
            int s=stk_mn.top().first;
            int l=stk_mn.top().second.first,r=stk_mn.top().second.second;
            seg.modify(1,l,r,s);
            L=l;
            stk_mn.pop();
        }
        seg.modify(1,L,i,-a[i]);
        stk_mn.push({a[i],{L,i}});
        L=i;
        while (!stk_mx.empty()&&stk_mx.top().first<=a[i]) {
            int s=stk_mx.top().first;
            int l=stk_mx.top().second.first,r=stk_mx.top().second.second;
            seg.modify(1,l,r,-s);
            L=l;
            stk_mx.pop();
        }
        seg.modify(1,L,i,a[i]);
        stk_mx.push({a[i],{L,i}});
        f[i]=mx-mn;
        if (i!=2)f[i]=min(f[i],seg.query(1,2,i-1));
        if (i!=n)seg.modify(1,i+1,i+1,f[i]);
    }
    cout<<f[n]<<endl;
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
    // T=read();
    while (T--){solve();}
    return 0;
}