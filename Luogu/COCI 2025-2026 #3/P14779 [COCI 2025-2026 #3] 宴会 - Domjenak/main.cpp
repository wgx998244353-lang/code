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
int n,m,d[N],mate[N],dp[N],id[N];
vector<int>e[N],f[N];
vector<int>ans;
inline void solve() {
    cin>>n>>m;
    n*=2;
    for (int i=1;i<=m;i++) {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
        d[u]++;d[v]++;
    }
    queue<int>q;
    for (int i=1;i<=n;i++)mate[i]=-1;
    for (int i=1;i<=n;i++)
        if (d[i]==1)q.push(i);
    while (!q.empty()) {
        int u=q.front();
        q.pop();
        if (mate[u]!=-1)continue;
        for (int i=0;i<(int)e[u].size();i++) {
            int v=e[u][i];
            if (mate[v]!=-1)continue;
            mate[u]=v;
            mate[v]=u;
            for (int j=0;j<(int)e[v].size();j++) {
                int son=e[v][j];
                if (son==u)continue;
                d[son]--;
                if (d[son]==1)q.push(son);
            }
        }
    }
    for (int i=1;i<=n;i++)d[i]=0;
    for (int i=1;i<=n;i++)
        for (int j=0;j<(int)e[mate[i]].size();j++) {
            int son=e[mate[i]][j];
            if (son==i)continue;
            f[i].push_back(son);
            d[son]++;
        }
    for (int i=1;i<=n;i++)
        if (!d[i]) {
            q.push(i);
            dp[i]=2;
            id[i]=0;
        }
    int mx=0,id_=0;
    while (!q.empty()) {
        int u=q.front();
        q.pop();
        if (mx<dp[u]) {
            mx=dp[u];
            id_=u;
        }
        for (int j=0;j<(int)f[u].size();j++) {
            int v=f[u][j];
            d[v]--;
            if (dp[v]<dp[u]+2) {
                dp[v]=dp[u]+2;
                id[v]=u;
            }
            if (!d[v])q.push(v);
        }
    }
    cout<<mx<<endl;
    while (id_) {
        ans.push_back(id_);
        id_=id[id_];
    }
    reverse(ans.begin(),ans.end());
    for (int i=0;i<(int)ans.size();i++) {
        int x=ans[i],y=mate[x];
        cout<<x<<" "<<y<<" ";
    }
    cout<<endl;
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