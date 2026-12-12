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
inline int MOD(int a){return (a%mod+mod)%mod;}
inline int add(int a,int b){return (a+b)%mod;}
inline int red(int a,int b){return (a-b+mod)%mod;}
inline int mul(int a,int b){return a*b%mod;}
inline int qpow(int a,int b) {
    a%=mod;
    int s=1;
    while (b) {
        if (b&1){s=mul(s,a);}
        a=mul(a,a);
        b/=2;
    }
    return s;
}
constexpr int N=3e6+5;
int n,m,q,k,a,b,p[N],inv[N];
inline int C(int n,int m) {
    if (n<0||m<0||m>n)return 0;
    return mul(p[n],mul(inv[n-m],inv[m]));
}
inline void solve() {
    cin>>n>>m>>q>>k>>a>>b;
    p[0]=inv[0]=1;
    for (int i=1;i<=N-5;i++)p[i]=mul(p[i-1],i);
    inv[N-5]=qpow(p[N-5],mod-2);
    for (int i=N-6;i>=1;i--)inv[i]=mul(inv[i+1],i+1);
    int ans=0,x=1;
    for (int i=0;i<=m;i++) {
        ans=add(ans,mul(x,mul(C(m,i),qpow(n-i,q))));
        x=-x;
    }
    ans=mul(ans,mul(qpow(k,q-m),n-m+1));
    cout<<MOD(ans)<<endl;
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