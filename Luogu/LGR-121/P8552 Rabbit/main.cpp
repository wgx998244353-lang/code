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
int n,vis[N],sum[N],fa[N];
vector<int>e[N];
int find(int x) {
    if (fa[x]==x)return x;
    return fa[x]=find(fa[x]);
}
inline void solve() {
    /*
     *1. 能放就放（贪心？）
     *2. 枚举c确定a,b
     *3. 如何处理非直接连接情况（合并？）
    */
    for (int i=1;i<=n;i++)e[i].clear();
    for (int i=1;i<=n;i++)vis[i]=0;
    cin>>n;
    for (int i=1;i<=n;i++) {
        fa[i]=i;
        sum[i]=1;
    }
    for (int i=1;i<n;i++) {
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    int ans=0;
    for (int i=1;i<=n;i++) {
        int u=i,sum_=0;
        int fu=find(u);
        //令u为ab路径上的c点
        for (int j=0;j<(int)e[u].size();j++) {
            int v=e[u][j],fv=find(v);
            if (v>u)continue;
            if (sum[fv])sum_++;
            fa[fv]=fu;
            sum[fu]+=sum[fv];
        }
        if (sum_>=2) {
            sum[fu]-=3;
            ans++;
        }
    }
    cout<<ans<<endl;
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