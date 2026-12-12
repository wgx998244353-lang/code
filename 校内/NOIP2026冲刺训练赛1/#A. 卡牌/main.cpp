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
constexpr int N=1e5+5;
int n,fa[N],vis[N],sum[N];
int find(int x) {
    if (x==fa[x])return x;
    return fa[x]=find(fa[x]);
}
inline void solve() {
    cin>>n;
    for (int i=1;i<=N-5;i++) {
        fa[i]=i;sum[i]=1;
        vis[i]=0;
    }
    int ans=0;
    for (int i=1;i<=n;i++) {
        int u,v;
        cin>>u>>v;
        int fu=find(u),fv=find(v);
        if (fu==fv) {
            ans-=vis[fu];
            vis[fu]|=1;
            ans+=vis[fu];
            cout<<ans<<" ";
            continue;
        }
        ans-=vis[fu]+(sum[fu]-1);
        ans-=vis[fv]+(sum[fv]-1);
        fa[fv]=fu;
        vis[fu]|=vis[fv];
        sum[fu]+=sum[fv];
        ans+=vis[fu]+(sum[fu]-1);
        cout<<ans<<" ";
    }
    cout<<endl;
}
/*
*/
signed main() {
    freopen("cardd.in","r",stdin);
    freopen("cardd.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}