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
constexpr int N=500+5;
int n,E,C[N][N],q[N];
vector<int>cnt[N];
inline void solve() {
    n=read();E=read();
    int ans=0;
    for (int i=1;i<=n;i++) {
        int e=min(E,i*(i-1)/2);
        ans=add(ans,mul(cnt[i][e],mul(n-i+1,mul(mul(C[n][i],q[n-i]),mul(C[n][i],q[n-i])))));
    }
    write(ans);
    putchar('\n');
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
    q[0]=1;
    for (int i=1;i<=500;i++)q[i]=mul(q[i-1],i);
    for (int i=0;i<=500;i++)C[i][0]=1;
    for (int i=1;i<=500;i++)
        for (int j=1;j<=i;j++)
            C[i][j]=add(C[i-1][j-1],C[i-1][j]);
    for (int i=0;i<=500;i++) {
        cnt[i].resize(1);
        cnt[i][0]=1;
    }
    for (int i=1;i<=500;i++) {
        int e=min((int)1e6,i*(i-1)/2);
        int e_=min((int)1e6,(i-1)*(i-2)/2);
        cnt[i].resize(e+5);
        for (int j=1;j<=e;j++) {
            cnt[i][j]=red(cnt[i-1][min(e_,j)],(j-i<0?0:cnt[i-1][j-i]));
            cnt[i][j]=add(cnt[i][j],cnt[i][j-1]);
        }
    }
    int T=1;
    T=read();
    while (T--){solve();}
    return 0;
}