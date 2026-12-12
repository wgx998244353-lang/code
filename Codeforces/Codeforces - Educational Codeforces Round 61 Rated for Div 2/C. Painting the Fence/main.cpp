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
int n,q,a[N],b[N],c[N],d[N];
struct node{int l,r;}e[N];
inline void solve() {
    cin>>n>>q;
    for (int i=1;i<=q;i++) {
        int l,r;
        cin>>l>>r;
        a[l]++;a[r+1]--;
        e[i]={l,r};
    }
    for (int i=1;i<=n;i++)a[i]+=a[i-1];
    int ans=0;
    for (int i=1;i<=n;i++) {
        if (a[i]!=0)ans++;
        if (a[i]!=1&&a[i]!=2)d[i]=1e18;
        else d[i]=a[i];
    }
    // for (int i=1;i<=n;i++)cout<<d[i]<<" ";
    // cout<<endl;
    int mn=1e18;
    for (int i=1;i<=q;i++) {
        int sum=0;
        for (int j=1;j<=n;j++)b[j]=d[j];
        for (int j=e[i].l;j<=e[i].r;j++) {
            b[j]--;
            if (!b[j])sum++;
        }
        for (int j=1;j<=n;j++)
            if (b[j]==1)c[j]=1;
            else c[j]=0;
        for (int j=1;j<=n;j++)
            c[j]+=c[j-1];
        for (int j=i+1;j<=q;j++)
            mn=min(mn,sum+c[e[j].r]-c[e[j].l-1]);
    }
    cout<<ans-mn<<endl;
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
    // T=read();
    while (T--){solve();}
    return 0;
}