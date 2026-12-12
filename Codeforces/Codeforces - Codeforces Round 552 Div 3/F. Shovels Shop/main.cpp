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
int n,m,k,a[N],b[N],dp[N];
inline void solve() {
    cin>>n>>m>>k;
    for (int i=1;i<=n;i++)cin>>a[i];
    sort(a+1,a+n+1);
    n=min(n,k);
    for (int i=1;i<=n;i++)a[i]+=a[i-1];
    for (int i=1;i<=m;i++) {
        int x,y;
        cin>>x>>y;
        if (x>n)continue;
        b[x]=max(b[x],y);
    }
    for (int i=0;i<=n;i++)dp[i]=1e18;
    dp[0]=0;
    for (int i=1;i<=n;i++)
        for (int j=0;j<i;j++)
            dp[i]=min(dp[i],dp[j]+(a[i]-a[j+b[i-j]]));
    cout<<dp[k]<<endl;
}
/*

*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}