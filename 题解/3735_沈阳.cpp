#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=(1ll<<61)-1;
constexpr int inv2=(mod+1)/2;
constexpr int N=10005,M=1000005;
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
inline int mul(int a,int b){return (__int128)a*b%mod;}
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
int n,m,eu[M],ev[M];
char ans[M];
int dp[N],tmp1[N],tmp2[N];
int fa[N],siz[N],xr[N],c0[N],c1[N];
int fac[N],ifac[N];
int find(int x) {
    if (fa[x]==x)return x;
    int p=fa[x];
    int r=find(p);
    xr[x]^=xr[p];
    fa[x]=r;
    return r;
}
void attach(int ru,int rv,int t) {
    fa[rv]=ru;
    xr[rv]=t;
    int x=(t?c1[rv]:c0[rv]);
    int y=(t?c0[rv]:c1[rv]);
    c0[ru]+=x;
    c1[ru]+=y;
    siz[ru]+=siz[rv];
}
pii merged_sizes(int ru,int rv,int t) {
    if (siz[ru]>=siz[rv])
        return {c0[ru]+(t?c1[rv]:c0[rv]),c1[ru]+(t?c0[rv]:c1[rv])};
    return {c0[rv]+(t?c1[ru]:c0[ru]),c1[rv]+(t?c0[ru]:c1[ru])};
}
// 当前背包 cur 里有一个“贡献 a 或 b”的物品。
// 把它退掉，结果放进 nxt。sum 是 cur 当前能凑到的最大和。
void remove_item(int *cur,int a,int b,int sum,int *nxt) {
    if (a>b)swap(a,b);
    for (int i=0;i<=2*n;i++)nxt[i]=0;
    int d=b-a;
    int lim=sum-b;
    if (d==0) {
        for (int s=0;s<=lim;s++)
            nxt[s]=mul(cur[s+a],inv2);
    }
    else {
        for (int s=0;s<=lim;s++) {
            int v=cur[s+a];
            if (s>=d)v=red(v,nxt[s-d]);
            nxt[s]=v;
        }
    }
}
// 把“贡献 c 或 d”的物品加入 cur，结果放进 nxt。
void add_item(int *cur,int c,int d,int *nxt) {
    if (c>d)swap(c,d);
    for (int i=0;i<=2*n;i++)nxt[i]=0;
    int lim=2*n-c-d;
    for (int s=0;s<=lim;s++) {
        int v=cur[s];
        if (!v)continue;
        nxt[s+c]=add(nxt[s+c],v);
        nxt[s+d]=add(nxt[s+d],v);
    }
}
inline void solve() {
    n=read();m=read();
    for (int i=1;i<=m;i++) {
        eu[i]=read();ev[i]=read();
        ans[i]='1';
    }
    ans[m+1]='\0';
    for (int i=1;i<=2*n;i++) {
        fa[i]=i;
        siz[i]=1;
        xr[i]=0;
        c0[i]=1;
        c1[i]=0;
    }
    int V=2*n;
    fac[0]=1;
    for (int i=1;i<=V;i++)fac[i]=mul(fac[i-1],i);
    ifac[V]=qpow(fac[V],mod-2);
    for (int i=V;i>=1;i--)ifac[i-1]=mul(ifac[i],i);
    for (int k=0;k<=V;k++)
        dp[k]=mul(fac[V],mul(ifac[k],ifac[V-k]));
    for (int i=m;i>=1;i--) {
        int u=eu[i],v=ev[i];
        int ru=find(u),rv=find(v);
        int pu=xr[u],pv=xr[v];
        if (ru==rv) {
            ans[i]=((pu^pv)?'0':'1');
            continue;
        }
        int a0=c0[ru],a1=c1[ru];
        int b0=c0[rv],b1=c1[rv];
        remove_item(dp,a0,a1,2*n,tmp1);
        remove_item(tmp1,b0,b1,2*n-a0-a1,tmp2);
        int t=pu^pv^1;
        pii s=merged_sizes(ru,rv,t);
        int c=min(s.first,s.second),d=max(s.first,s.second);
        int ways=0;
        if (n>=c)ways=add(ways,tmp2[n-c]);
        if (n>=d)ways=add(ways,tmp2[n-d]);
        bool flag=(ways!=0);
        if (!flag) {
            t=pu^pv;
            s=merged_sizes(ru,rv,t);
            c=min(s.first,s.second);
            d=max(s.first,s.second);
        }
        ans[i]=(flag?'0':'1');
        add_item(tmp2,c,d,dp);
        if (siz[ru]<siz[rv])swap(ru,rv);
        attach(ru,rv,t);
    }
    cout<<(ans+1)<<endl;
}
/*
*/
signed main() {
    // freopen("shenyang.in","r",stdin);
    // freopen("shenyang.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}
