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
int n;
struct Fraction {
    int p,q;
    bool operator<(const Fraction &f) const {
        return (__int128)p*f.q<(__int128)f.p*q;
    }
}ans;
struct edge{int a,b;}e[N];
bool cmp(edge et,edge ft){return et.b*ft.a<ft.b*et.a;}
inline void solve() {
    cin>>n;
    int s=0,t=0;
    for (int i=1;i<=n;i++) {
        cin>>e[i].a;
        s+=abs(e[i].a);
    }
    for (int i=1;i<=n;i++) {
        cin>>e[i].b;
        t+=abs(e[i].b);
    }
    ans={min(s,t),1};
    s=t=0;
    for (int i=1;i<=n;i++) {
        if (e[i].a<0) {
            e[i].a*=-1;
            e[i].b*=-1;
        }
        s-=e[i].a;
        if (e[i].a)t+=e[i].b;
        else t+=abs(e[i].b);
    }
    sort(e+1,e+n+1,cmp);
    for (int i=1;i<=n;i++) {
        if (!e[i].a)continue;
        ans=min(ans,{e[i].b*s+e[i].a*t,e[i].a});
        ans=min(ans,{e[i].b*s+e[i].a*t,abs(e[i].b)});
        s+=e[i].a*2;
        t-=e[i].b*2;
    }
    int GCD=gcd(ans.p,ans.q);
    ans.p/=GCD;ans.q/=GCD;
    cout<<ans.p<<" "<<ans.q<<endl;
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