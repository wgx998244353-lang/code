#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
int mod;
// constexpr int mod=1e9+7;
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
constexpr int N=305;
int n,m;
struct Matrix{
    int n,m,a[N][N];
}a,b,c;
__int128 res[N][N];
inline Matrix mul_matrix(const Matrix &a,const Matrix &b) {
    for (int i=1;i<=a.n;i++)
        for (int j=1;j<=b.m;j++)
            res[i][j]=0;
    for (int i=1;i<=a.n;i++)
        for (int j=1;j<=a.m;j++)
            for (int k=1;k<=b.m;k++)
                res[i][k]+=a.a[i][j]*b.a[j][k];
    c.n=a.n;c.m=a.m;
    for (int i=1;i<=c.n;i++)
        for (int j=1;j<=c.m;j++)
            c.a[i][j]=res[i][j]%mod;
    return c;
}
inline Matrix qpow_matrix(Matrix a,int b) {
    Matrix s=a;
    b--;
    while (b) {
        if (b&1)s=mul_matrix(s,a);
        a=mul_matrix(a,a);
        b>>=1;
    }
    return s;
}
inline void solve() {
    n=read();m=read();mod=read();
    if (n==1) {
        write(m%mod);
        putchar('\n');
        return;
    }
    a.n=1;a.m=m*2+1;
    b.n=b.m=m*2+1;
    for (int i=1;i<=m;i++)a.a[1][i]=1;
    a.a[1][m+1]=m;
    b.a[m*2+1][m*2+1]=1;
    for (int i=1;i<=m;i++) {
        b.a[i][m*2+1]=add(b.a[i][m*2+1],1);
        for (int j=1;j<=i;j++) {
            b.a[j+m][i]=add(b.a[j+m][i],i);
            if (j!=1)b.a[j-1][i+m]=red(b.a[j-1][i+m],m-i+1);
        }
        for (int j=1;j<i;j++)b.a[j][i]=red(b.a[j][i],i-j);
        for (int j=1;j<=i;j++)b.a[j+m][i+m]=add(b.a[j+m][i+m],m-i+1);
        for (int j=i+1;j<=m;j++)b.a[j+m][i+m]=add(b.a[j+m][i+m],m-j+1);
    }
    b=qpow_matrix(b,n-1);
    a=mul_matrix(a,b);
    int ans=a.a[1][m*2+1];
    for (int i=1;i<=m;i++)ans=add(ans,a.a[1][i]);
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
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}