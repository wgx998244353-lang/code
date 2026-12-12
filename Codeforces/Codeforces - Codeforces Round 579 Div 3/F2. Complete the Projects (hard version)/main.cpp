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
int n,r,t1,t2,dp[N];
struct edge{int a,b;}e[N],f[N];
bool cmp(edge et,edge ft){return et.a<ft.a;}
bool cp1(edge et,edge ft){return et.a+et.b>ft.a+ft.b;}
inline void solve() {
    cin>>n>>r;
    for (int i=1;i<=n;i++) {
        int a,b;
        cin>>a>>b;
        if (b>=0)e[++t1]={a,b};
        else f[++t2]={a,b};
    }
    sort(e+1,e+t1+1,cmp);
    int ans=0;
    for (int i=1;i<=t1;i++)
        if (r>=e[i].a) {
            ans++;
            r+=e[i].b;
        }
    sort(f+1,f+t2+1,cp1);
    for (int i=0;i<=r;i++)dp[i]=-1e18;
    dp[r]=0;
    for (int i=1;i<=t2;i++)
        for (int j=max(f[i].a,-f[i].b);j<=r;j++)
            dp[j+f[i].b]=max(dp[j+f[i].b],dp[j]+1);
    int mx=0;
    for (int i=0;i<=r;i++)mx=max(mx,dp[i]);
    cout<<ans+mx<<endl;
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