#include<bits/stdc++.h>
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
constexpr int N=1e5+5;
int n,k,a[N],b[32],tree[N*32][32],sum[N*32],d[N*32][32],t1;
void insert(int x) {
    int p=0;
    for (int i=30;i>=0;i--) {
        int id=0;
        if (x&(1ll<<i))id=1;
        if (!tree[p][id])tree[p][id]=++t1;
        p=tree[p][id];
        sum[p]++;
        for (int j=0;j<=30;j++) {
            int id_=0;
            if (x&(1ll<<j))id_=1;
            d[p][j]+=id_;
        }
    }
}
void query(int x) {
    int p=0,xt=0;
    for (int i=30;i>=0;i--) {
        int id=0;
        if (x&(1ll<<i))id=1;
        if (!tree[p][id^1])p=tree[p][id];
        else if (!tree[p][id])p=tree[p][id^1];
        else {
            if (xt+sum[tree[p][id^1]]<=k-1) {
                xt+=sum[tree[p][id^1]];
                for (int j=0;j<=30;j++)
                    b[j]+=d[tree[p][id^1]][j];
                p=tree[p][id];
            }
            else p=tree[p][id^1];
        }
    }
    for (int i=0;i<=30;i++)
        if (d[p][i])b[i]+=min(k-1-xt,sum[p]);
}
inline void solve() {
    cin>>n>>k;
    for (int i=1;i<=n;i++)cin>>a[i];
    sort(a+1,a+n+1);
    long long mx=0;
    for (int i=1;i<=n;i++) {
        if (i>=k) {
            for (int j=0;j<=30;j++)b[j]=0;
            query(a[i]);
            long long ans=0;
            for (int j=0;j<=30;j++)
                if (a[i]&(1ll<<j))ans+=(k-1-b[j])*(1ll<<j);
                else ans+=b[j]*(1ll<<j);
            mx=max(mx,ans);
        }
        insert(a[i]);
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
    // cin>>T;
    while (T--){solve();}
    return 0;
}