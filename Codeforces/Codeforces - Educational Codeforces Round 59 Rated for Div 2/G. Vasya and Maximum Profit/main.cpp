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
constexpr int N=3e5+5;
int n,a,d[N],c[N];
stack<pii>stk;
struct node{int l,r,ans,tag;};
struct segtree {
    node tree[N*4];
    void up(int p) {
        tree[p].ans=max(tree[p*2].ans,tree[p*2+1].ans);
    }
    void update(int p,int val) {
        tree[p].ans+=val;
        tree[p].tag+=val;
    }
    void down(int p) {
        if (!tree[p].tag)return;
        update(p*2,tree[p].tag);
        update(p*2+1,tree[p].tag);
        tree[p].tag=0;
    }
    void build(int p,int l,int r) {
        tree[p].l=l;tree[p].r=r;
        tree[p].ans=tree[p].tag=0;
        if (l==r)return;
        int mid=(l+r)/2;
        build(2*p,l,mid);
        build(2*p+1,mid+1,r);
        up(p);
    }
    void modify(int p,int l,int r,int val) {
        if (l<=tree[p].l&&tree[p].r<=r) {
            update(p,val);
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
        if (l<=tree[p*2].r&&tree[p*2+1].l<=r)return max(query(p*2,l,r),query(p*2+1,l,r));
        if (l<=tree[p*2].r)return query(p*2,l,r);
        return query(p*2+1,l,r);
    }
}seg;
inline void solve() {
    cin>>n>>a;
    seg.build(1,1,n);
    int ans_mx=0;
    for (int i=1;i<=n;i++) {
        cin>>d[i]>>c[i];
        seg.modify(1,1,i,-c[i]);
        seg.modify(1,1,i,a);
        if (i!=1) {
            int l=i-1;
            while (!stk.empty()) {
                pii p=stk.top();
                if (p.first>=(d[i]-d[i-1])*(d[i]-d[i-1]))break;
                seg.modify(1,p.second,l,p.first);
                seg.modify(1,p.second,l,-(d[i]-d[i-1])*(d[i]-d[i-1]));
                l=p.second-1;
                stk.pop();
            }
            stk.push({(d[i]-d[i-1])*(d[i]-d[i-1]),l+1});
        }
        stk.push({0,i});
        ans_mx=max(ans_mx,seg.query(1,1,i));
    }
    cout<<ans_mx<<endl;
}
/*

*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}