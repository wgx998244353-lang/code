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
constexpr int N=10+5;
int a[N][N],id[N][N],tot;
struct node{int x,y;}rk[N*N];
double dp[N*N],f[N*N],g[N*N];
inline void solve() {
    for (int i=1;i<=10;i++)
        for (int j=1;j<=10;j++)
            cin>>a[i][j];
    int xt=10,yt=1,op=1,end=10;
    while (true) {
        id[xt][yt]=++tot;
        rk[tot]={xt,yt};
        // cout<<xt<<" "<<yt<<endl;
        if (xt==1&&yt==1)break;
        if (yt==end) {
            xt--;
            op*=-1;
            if (end==10)end=1;
            else end=10;
        }
        else yt+=op;
    }
    f[tot]=0;dp[tot]=1e18;
    g[tot]=0;
    for (int i=tot-1;i>=1;i--) {
        int x=rk[i].x,y=rk[i].y;
        if (a[x][y]!=0) {
            int xx=x-a[x][y],yy=y;
            dp[i]=f[id[xx][yy]];
        }
        else dp[i]=1e18;
        /*
         x=min(6,tot-i)
         i+j<=tot
         f[i]=(∑{i<=x}g[i+j]/6+∑{x<i<=6}f[i]/6)+1
         f[i]=(∑{i<=x}g[i+j]+6)/min(6,tot-i)
        */
        f[i]=6;
        for (int j=1;j<=6;j++) {
            if (i+j>tot)continue;
            f[i]+=g[i+j];
        }
        f[i]/=(double)min(6ll,tot-i);
        g[i]=min(dp[i],f[i]);
    }
    printf("%.10lf",g[1]);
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