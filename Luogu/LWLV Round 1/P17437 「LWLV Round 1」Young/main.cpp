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
inline int MOD(int a){return (a%mod+mod)%mod;}
inline int add(int a,int b){return (MOD(a)+MOD(b))%mod;}
inline int red(int a,int b){return (MOD(a)-MOD(b)+mod)%mod;}
inline int mul(int a,int b){return MOD(a)*MOD(b)%mod;}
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
constexpr int N=5e5+5;
int n,sum[N],ans,all_sum;
struct node {
    int dis,id;
    bool operator < (const node &a) const {
        return dis<a.dis;
    }
    bool operator > (const node &a) const {
        return dis>a.dis;
    }
};
struct toge {node Fi,Se;}mx[N],mn[N],ans_mx[N],ans_mn[N];
vector<int>Edge[N];
void add(toge &at,node bt,int op) {
    if ((op?(at.Fi>bt):(at.Fi<bt))) {
        at.Se=at.Fi;
        at.Fi=bt;
    }
    else if ((op?(at.Se>bt):(at.Se<bt)))
        at.Se=bt;
}
void red(toge &at,int id) {
    if (at.Fi.id==id)
        at.Fi=at.Se;
}
void dfs_Fi(int u,int fa) {
    mx[u].Fi=mx[u].Se={(int)-1e18,0};
    mn[u].Fi=mn[u].Se={(int)1e18,0};
    for (int i=0;i<(int)Edge[u].size();i++) {
        int v=Edge[u][i];
        if (v==fa)continue;
        dfs_Fi(v,u);
        sum[u]+=sum[v];
        node mx_Fi=mx[v].Fi,mn_Fi=mn[v].Fi;
        if (mx_Fi<node{sum[v],0})mx_Fi={sum[v],0};
        if (mn_Fi>node{sum[v],0})mn_Fi={sum[v],0};
        mx_Fi.id=mn_Fi.id=v;
        add(mx[u],mx_Fi,0);
        add(mn[u],mn_Fi,1);
    }
}
void dfs_Se(int u,int fa) {
    for (int i=0;i<(int)Edge[u].size();i++) {
        int v=Edge[u][i];
        mx[u]=ans_mx[u];mn[u]=ans_mn[u];
        red(mx[u],v);red(mn[u],v);
        int l=-5e10,r=5e10;
        while (l<=r) {
            int mid=(l+r)/2;
            int num=0;
            if (sum[v]>=mid)num++;
            if (mx[u].Fi.dis>=mid||all_sum-sum[v]-mn[u].Fi.dis>=mid)num++;
            if (num==2)l=mid+1;
            else r=mid-1;
        }
        ans=max(ans,r);
        if (v==fa)continue;
        sum[u]=all_sum-sum[v];
        ans_mx[v]=mx[v];ans_mn[v]=mn[v];
        node mx_Fi=mx[u].Fi,mn_Fi=mn[u].Fi;
        if (mx_Fi<node{sum[u],0})mx_Fi={sum[u],0};
        if (mn_Fi>node{sum[u],0})mn_Fi={sum[u],0};
        mx_Fi.id=mn_Fi.id=u;
        add(ans_mx[v],mx_Fi,0);
        add(ans_mn[v],mn_Fi,1);
        dfs_Se(v,u);
    }
}
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++)cin>>sum[i];
    for (int i=1;i<n;i++) {
        int u,v;
        cin>>u>>v;
        Edge[u].push_back(v);
        Edge[v].push_back(u);
    }
    ans=-1e18;
    dfs_Fi(1,0);
    ans_mx[1]=mx[1];
    ans_mn[1]=mn[1];
    all_sum=sum[1];
    dfs_Se(1,0);
    cout<<ans<<endl;
}
/*
3
1 2 5
1 3 5

100010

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