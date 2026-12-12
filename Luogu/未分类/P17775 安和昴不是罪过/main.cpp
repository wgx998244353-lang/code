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
int n;
struct Matrix{
    int n,m,a[N][N];
}f,dt;
inline Matrix mul_matrix(Matrix at,Matrix bt) {
    Matrix ct={};
    ct.n=at.n;ct.m=bt.m;
    for (int i=1;i<=at.n;i++)
        for (int j=1;j<=at.m;j++)
            for (int k=1;k<=bt.m;k++)
                ct.a[i][k]=add(ct.a[i][k],mul(at.a[i][j],bt.a[j][k]));
    return ct;
}
inline Matrix qpow_matrix(Matrix at,int bt) {
    Matrix s=at;
    bt--;
    while (bt) {
        if (bt&1)s=mul_matrix(s,at);
        at=mul_matrix(at,at);
        bt>>=1;
    }
    return s;
}
inline void solve() {
    cin>>n;
    int ans=qpow(2,n);
    f.n=1;f.m=2;
    f.a[1][1]=0;f.a[1][2]=1;
    dt.n=2;dt.m=2;
    dt.a[1][1]=0;dt.a[1][2]=1;
    dt.a[2][1]=1;dt.a[2][2]=1;
    f=mul_matrix(f,qpow_matrix(dt,n));
    ans=red(ans,mul(2ll,f.a[1][1]));
    cout<<ans<<endl;
}
/*
2^n-(ans_0_n)
ans_0:0...010...010...010...010...0
ans_0_i=ans_0_i-1+ans_0_i-2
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