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
constexpr int N=1e6+5;
int n,a[N],b[N],t1;
inline void solve() {
    t1=0;
    cin>>n;
    for (int i=1;i<=n;i++)cin>>a[i];
    sort(a+1,a+n+1);
    for (int i=1;i<=n;i++)
        if (a[i]!=a[i-1])b[++t1]=a[i];
    int mx=-1e18;
    for (int i=1;i<=t1;i++) {
        int id=0;
        for (int j=i-1;j>=1;j--)
            if (b[i]%b[j]!=0) {
                id=j;
                break;
            }
        if (!id) {
            mx=max(mx,b[i]);
            continue;
        }
        int id_=0;
        for (int j=id-1;j>=1;j--)
            if (b[i]%b[j]!=0&&b[id]%b[j]!=0) {
                id_=j;
                break;
            }
        if (!id_) {
            mx=max(mx,b[i]+b[id]);
            continue;
        }
        mx=max(mx,b[i]+b[id]+b[id_]);
    }
    cout<<mx<<endl;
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