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
int n,d[N],sz[N];
vector<int>e[N];
inline void solve() {
    for (int i=1;i<=n;i++) {
        d[i]=0;
        e[i].clear();
    }
    cin>>n;
    for (int i=1;i<=n;i++) {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
        d[u]++;d[v]++;
    }
    queue<int>q;
    for (int i=1;i<=n;i++)sz[i]=1;
    for (int i=1;i<=n;i++)
        if (d[i]==1)q.push(i);
    while (!q.empty()) {
        int u=q.front();
        q.pop();
        for (int i=0;i<(int)e[u].size();i++) {
            int v=e[u][i];
            d[v]--;
            if (d[v]!=0)sz[v]+=sz[u];
            if (d[v]==1)q.push(v);
        }
    }
    int ans=0;
    for (int i=1;i<=n;i++)
        if (d[i]==2)ans+=sz[i]*(sz[i]-1)/2;
    cout<<n*(n-1)-ans<<endl;
}
/*
20-5
011011
011110
110110
111100
*/
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    T=read();
    while (T--){solve();}
    return 0;
}