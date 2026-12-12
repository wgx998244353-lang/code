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
constexpr int N=500+5;
int n,k,a,b,mx,mn;
void get_ans(int l,int r) {
    int len=0;
    if (l<r)len=r-l;
    else len=(r+n*k)-l;
    int ans=(n*k)/gcd(n*k,len);
    mx=max(mx,ans);
    mn=min(mn,ans);
}
inline void solve() {
    cin>>n>>k>>a>>b;
    mx=-1e18;mn=1e18;
    int l=0,r=0;
    for (int i=0;i<n;i++) {
        int id=i*k+1;
        l=1+a;r=(id+b-1)%(n*k)+1;
        get_ans(l,r);
        l=1+a;r=(id-b+(n*k)-1)%(n*k)+1;
        get_ans(l,r);
    }
    for (int i=0;i<n;i++) {
        int id=i*k+1;
        l=(n*k)-a+1;r=(id+b-1)%(n*k)+1;
        get_ans(l,r);
        l=(n*k)-a+1;r=(id-b+(n*k)-1)%(n*k)+1;
        get_ans(l,r);
    }
    cout<<mn<<" "<<mx<<endl;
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