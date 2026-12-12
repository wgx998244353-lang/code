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
constexpr int N=1e6+5,M=(1ll<<20)+5;
int n,a[N],b[N],ans[M];
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++)cin>>a[i];
    int tr_ans=1e18;
    for (int i=0;i<20;i++) {
        int x=(1ll<<i),s=0;
        for (int j=1;j<=n;j++) {
            b[j]=(a[j]-1)/x+1;
            s+=b[j]*x-a[j];
        }
        s+=i;
        for (int j=1;j<=n;j++) {
            int mn=ans[b[j]],b_=b[j];
            for (int k=0;k+i<20;k++)
                if (!(b[j]&(1ll<<k))) {
                    b[j]^=(1ll<<k);
                    mn=min(mn,(b[j]-b_)*x+ans[b[j]]);
                    b[j]^=(1ll<<k);
                }
                else b[j]^=(1ll<<k);
            s+=mn;
        }
        tr_ans=min(tr_ans,s);
    }
    cout<<tr_ans<<endl;
}
/*
a[i]<l
r<a[i+1]
*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    ans[0]=0;
    for (int i=1;i<=(1ll<<20);i++)
        if (i%2==0)ans[i]=ans[i/2]+1;
        else ans[i]=ans[i-1]+1;
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}