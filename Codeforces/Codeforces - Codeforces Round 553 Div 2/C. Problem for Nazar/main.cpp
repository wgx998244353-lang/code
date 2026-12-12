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
inline int MOD(int a){return (a%mod+mod)%mod;}
inline int add(int a,int b){return (MOD(a)+MOD(b))%mod;}
inline int red(int a,int b){return (MOD(a)-MOD(b)+mod)%mod;}
inline int mul(int a,int b){return MOD(a)*MOD(b)%mod;}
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
constexpr int N=1e6+5;
int l,r;
int ans(int sum) {
    int x[2]={0,0},op=0,z=1;
    while (x[0]+x[1]+z<sum) {
        x[op]+=z;
        op^=1;
        z*=2;
    }
    x[op]+=min(sum-x[0]-x[1],z);
    return add(mul(x[0],x[0]),mul(add(x[1],1),x[1]));
}
inline void solve() {
    cin>>l>>r;
    cout<<red(ans(r),ans(l-1))<<endl;
}
/*
dp+容斥?
abcd
cadb
abcde
bdace
abcdef
bdface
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