#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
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
int n,m,a[N];
struct node {int l,r,ans_min,ans_max;};
struct segtree {
    node tree[N*4];
    node merge(node a,node b) {
        node c={};
        c.l=a.l;c.r=b.r;
        c.ans_min=min(a.ans_min,b.ans_min);
        c.ans_max=max(a.ans_max,b.ans_max);
        return c;
    }
    void up(int p) {
        tree[p]=merge(tree[p*2],tree[p*2+1]);
    }
    void build(int p,int l,int r) {
        tree[p].l=l;tree[p].r=r;
        if (l==r) {
            tree[p].ans_max=tree[p].ans_min=a[l];
            return;
        }
        int mid=(l+r)/2;
        build(p*2,l,mid);
        build(p*2+1,mid+1,r);
        up(p);
    }
    node query(int p,int l,int r) {
        if (l<=tree[p].l&&tree[p].r<=r)return tree[p];
        if (l<=tree[p*2].r&&tree[p*2+1].l<=r)return merge(query(p*2,l,r),query(p*2+1,l,r));
        if (l<=tree[p*2].r)return query(p*2,l,r);
        return query(p*2+1,l,r);
    }
}seg;
inline void solve() {
    cin>>n>>m;
    for (int i=1;i<=n;i++) {
        char c;
        cin>>c;
        if (c=='+')a[i]=1;
        else a[i]=-1;
        a[i]+=a[i-1];
    }
    seg.build(1,1,n);
    for (int i=1;i<=m;i++) {
        int l,r;
        cin>>l>>r;
        int sum=a[r]-a[l-1];
        int ans_max=0,ans_min=0;
        if (l!=1) {
            node left=seg.query(1,1,l-1);
            ans_max=max(ans_max,left.ans_max);
            ans_min=min(ans_min,left.ans_min);
        }
        if (r!=n) {
            node right=seg.query(1,r+1,n);
            ans_max=max(ans_max,right.ans_max-sum);
            ans_min=min(ans_min,right.ans_min-sum);
        }
        cout<<ans_max-ans_min+1<<endl;
    }
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}