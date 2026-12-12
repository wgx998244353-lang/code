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
        mul(a,a);
        b>>=1;
    }
    return s;
}
constexpr int N=500+5;
int n,m,a[N],p[N],f[2][N][N],dp[2][N][N],g[N][N],h[N][N],d[N][N],b[N][N];
inline void solve() {
    cin>>n>>m;
    for (int i=1;i<=n;i++)cin>>a[i];
    for (int i=1;i<=n;i++)cin>>p[i];
    dp[0][0][0]=g[0][0]=1;
    for (int i=1;i<=n;i++) {
        int cur=i%2,pre=(i+1)%2;
        for (int j=0;j<=m;j++)
            for (int k=0;k<=m;k++)
                dp[cur][j][k]=0;
        if (a[i]) {
            for (int j=0;j<=m;j++) {
                d[j][0]=dp[pre][j][0];
                for (int k=1;k<=m;k++)
                    d[j][k]=add(d[j][k-1],dp[pre][j][k]);
            }
            for (int j=a[i];j<=m;j++) {
                for (int k=0;k<=m;k++) {
                    if (k+a[i]<=m)dp[cur][j][k]=add(dp[cur][j][k],dp[pre][j-a[i]][k+a[i]]);
                    if (k-a[i]>=0)dp[cur][j][k]=add(dp[cur][j][k],dp[pre][j-a[i]][k-a[i]]);
                }
                if (min(j-a[i],a[i]-1)>=0)
                    dp[cur][j][0]=add(dp[cur][j][0],mul(d[j-a[i]][min(j-a[i],a[i]-1)],p[i]));
            }
        }
        else {
            for (int j=0;j<=m;j++) {
                for (int k=0;k<=m;k++) {
                    d[j][k]=dp[pre][j][k];
                    if (j&&k)d[j][k]=add(d[j][k],d[j-1][k-1]);
                    b[j][k]=dp[pre][j][k];
                    if (j&&k!=m)b[j][k]=add(b[j][k],b[j-1][k+1]);
                }
            }
            int s=0;
            for (int j=1;j<=m;j++) {
                s=add(s,b[j-1][0]);
                for (int k=0;k<=j;k++) {
                    if (k!=m)dp[cur][j][k]=add(dp[cur][j][k],b[j-1][k+1]);
                    if (k!=0)dp[cur][j][k]=add(dp[cur][j][k],d[j-1][k-1]);
                }
                dp[cur][j][0]=add(dp[cur][j][0],mul(s,p[i]));
            }
        }
        for (int j=0;j<=m;j++)g[i][j]=dp[cur][j][0];
    }
    f[(n+1)%2][0][0]=h[n+1][0]=1;
    for (int i=n;i>=1;i--) {
        int cur=i%2,pre=(i+1)%2;
        for (int j=0;j<=m;j++)
            for (int k=0;k<=m;k++)
                f[cur][j][k]=0;
        if (a[i]) {
            for (int j=0;j<=m;j++) {
                d[j][0]=f[pre][j][0];
                for (int k=1;k<=m;k++)
                    d[j][k]=add(d[j][k-1],f[pre][j][k]);
            }
            for (int j=a[i];j<=m;j++) {
                for (int k=0;k<=m;k++) {
                    if (k+a[i]<=m)f[cur][j][k]=add(f[cur][j][k],f[pre][j-a[i]][k+a[i]]);
                    if (k-a[i]>=0)f[cur][j][k]=add(f[cur][j][k],f[pre][j-a[i]][k-a[i]]);
                }
                if (min(j-a[i],a[i]-1)>=0) {
                    f[cur][j][0]=add(f[cur][j][0],mul(d[j-a[i]][min(j-a[i],a[i]-1)],p[i]));
                    h[i][j]=mul(d[j-a[i]][min(j-a[i],a[i]-1)],p[i]);
                }
            }
        }
        else {
            for (int j=0;j<=m;j++) {
                for (int k=0;k<=m;k++) {
                    d[j][k]=f[pre][j][k];
                    if (j&&k)d[j][k]=add(d[j][k],d[j-1][k-1]);
                    b[j][k]=f[pre][j][k];
                    if (j&&k!=m)b[j][k]=add(b[j][k],b[j-1][k+1]);
                }
            }
            int s=0;
            for (int j=1;j<=m;j++) {
                s=add(s,b[j-1][0]);
                for (int k=0;k<=j;k++) {
                    if (k!=m)f[cur][j][k]=add(f[cur][j][k],b[j-1][k+1]);
                    if (k!=0)f[cur][j][k]=add(f[cur][j][k],d[j-1][k-1]);
                }
                f[cur][j][0]=add(f[cur][j][0],mul(s,p[i]));
                h[i][j]=mul(s,p[i]);
            }
        }
    }
    int ans=0;
    for (int i=0;i<=n;i++)
        for (int j=0;j<=m;j++)
            ans=add(ans,mul(g[i][j],h[i+1][m-j]));
    cout<<ans<<endl;
}
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}