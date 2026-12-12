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
constexpr int N=1e5+5,W=50+5,S=2e3+5;
int n,t1,d[N],f[N][S],ans[S];
inline void solve() {
    cin>>n;
    t1=0;
    d[++t1]=0;
    d[++t1]=0;
    bool flag=true;
    int sum=0,s_1=0;
    for (int i=1;i<=n;i++) {
        char c;
        cin>>c;
        if (c=='0') {
            if (!flag)d[++t1]=sum;
            sum=0;
        }
        else sum++;
        if (c=='0')flag=false;
        else s_1++;
    }
    if (!flag)d[++t1]=sum;
    for (int i=1;i<=t1+1;i++)
        for (int j=0;j<=s_1;j++)
            f[i][j]=0;
    f[t1+1][0]=1;
    int s=0;
    for (int i=t1;i>=1;i--) {
        s+=d[i];
        for (int j=d[i];j<=s;j++)
            f[i][j]=f[i+1][j-d[i]];
        for (int j=0;j<=s;j++) {
            if (j==0)ans[j]=f[i][j];
            else ans[j]=add(ans[j-1],f[i][j]);
        }
        for (int j=0;j<=s;j++)
            f[i][j]=red(ans[s],(j?ans[j-1]:0));
    }
    cout<<f[1][0]<<endl;
}
/*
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