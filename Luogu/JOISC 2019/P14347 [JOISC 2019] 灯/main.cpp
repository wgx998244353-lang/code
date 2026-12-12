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
constexpr int N=2e6+5;
int n,f[N][3][2],a[N],b[N];
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++) {
        char c;
        cin>>c;
        a[i]=c-'0';
    }
    for (int i=1;i<=n;i++) {
        char c;
        cin>>c;
        b[i]=c-'0';
    }
    for (int i=0;i<=n;i++)
        for (int j=0;j<3;j++)
            for (int k=0;k<2;k++)
                f[i][j][k]=1e18;
    f[0][2][0]=0;
    for (int i=1;i<=n;i++) {
        for (int j=0;j<3;j++) {
            for (int k=0;k<2;k++) {
                for (int j_=0;j_<3;j_++) {
                    int id=j_;
                    if (j_==2)id=a[i];
                    for (int k_=0;k_<2;k_++) {
                        if ((id^k_)!=b[i])continue;
                        int w=0;
                        if (j!=j_&&j_!=2)w++;
                        if (k!=k_&&k_!=0)w++;
                        f[i][j_][k_]=min(f[i][j_][k_],f[i-1][j][k]+w);
                    }
                }
            }
        }
    }
    int ans=1e18;
    for (int i=0;i<3;i++)
        for (int j=0;j<2;j++)
            ans=min(ans,f[n][i][j]);
    cout<<ans<<endl;
}
/*
2*2*1*2*1
8

2*1*
*/
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}