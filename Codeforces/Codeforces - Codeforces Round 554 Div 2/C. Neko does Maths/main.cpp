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
int a,b;
inline void solve() {
    cin>>a>>b;
    if (a<b)swap(a,b);
    int c=a-b,mn=a*b/gcd(a,b),ans=0;
    for (int i=1;i*i<=c;i++)
        if (c%i==0) {
            int k=((a-1)/i+1)*i-a;
            if (mn>(a+k)*(b+k)/i) {
                mn=(a+k)*(b+k)/i;
                ans=1e18;
            }
            if (mn==(a+k)*(b+k)/i)ans=min(ans,k);
            if (i*i!=c) {
                k=((a-1)/(c/i)+1)*(c/i)-a;
                if (mn>(a+k)*(b+k)/(c/i)) {
                    mn=(a+k)*(b+k)/(c/i);
                    ans=1e18;
                }
                if (mn==(a+k)*(b+k)/(c/i))ans=min(ans,k);
            }
        }
    cout<<ans<<endl;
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