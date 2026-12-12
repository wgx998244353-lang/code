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
constexpr int N=1e6+5;
int n,dp[N];
vector<int>e[N];
void dfs(int u,int fa,int x) {
    dp[u]=-1e18;
    int son_sum=0,sum=0;
    bool flag=false;
    for (int i=0;i<(int)e[u].size();i++) {
        int v=e[u][i];
        if (v==fa)continue;
        son_sum++;
        dfs(v,u,x);
        if (dp[v]==1)sum++;
        if (dp[v]<1)flag=true;
        dp[u]=max(dp[u],dp[v]-1);
    }
    if (!son_sum)dp[u]=x;
    if (flag||sum>1)dp[u]=-1;
    else if (sum==1)dp[u]=0;
}
bool ck(int x) {
    dfs(1,0,x);
    if (dp[1]>=0)return true;
    return false;
}
inline void solve() {
    for (int i=1;i<=n;i++)e[i].clear();
    cin>>n;
    for (int i=1;i<n;i++) {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int l=1,r=n;
    while (l<r) {
        int mid=(l+r)/2;
        if (!ck(mid))l=mid+1;
        else r=mid;
    }
    cout<<l<<endl;
}
/*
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