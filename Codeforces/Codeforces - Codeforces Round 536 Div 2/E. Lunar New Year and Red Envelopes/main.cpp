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
constexpr int N=1e5+5,M=200+5;
int n,m,k,dp[N][M];
pii nxt[N];
vector<pair<pii,bool>>vt[N];
multiset<pii>st;
inline void solve() {
    cin>>n>>m>>k;
    for (int i=1;i<=k;i++) {
        int s,t,d,w;
        cin>>s>>t>>d>>w;
        vt[s].push_back({{w,d},0});
        vt[t+1].push_back({{w,d},1});
    }
    for (int i=0;i<=n+1;i++) {
        for (int j=0;j<(int)vt[i].size();j++) {
            pii wd=vt[i][j].first;
            int op=vt[i][j].second;
            if (op==0)st.insert(wd);
            else st.erase(st.find(wd));
        }
        if (st.begin()!=st.end())nxt[i]=*prev(st.end());
        else nxt[i]={-1,-1};
    }
    for (int i=0;i<=n+1;i++)
        for (int j=0;j<=m;j++)
            dp[i][j]=1e18;
    dp[0][0]=0;
    for (int i=0;i<=n;i++) {
        if (nxt[i].first==-1) {
            for (int j=0;j<=m;j++)
                dp[i+1][j]=min(dp[i+1][j],dp[i][j]);
            continue;
        }
        for (int j=1;j<=m;j++)
            dp[i+1][j]=min(dp[i+1][j],dp[i][j-1]);
        for (int j=0;j<=m;j++)
            dp[nxt[i].second+1][j]=min(dp[nxt[i].second+1][j],dp[i][j]+nxt[i].first);
    }
    int ans=1e18;
    for (int i=0;i<=m;i++)ans=min(ans,dp[n+1][i]);
    cout<<ans<<endl;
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