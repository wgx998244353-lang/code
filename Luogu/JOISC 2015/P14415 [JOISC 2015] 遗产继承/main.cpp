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
constexpr int N=1e3+5,M=3e5+5,K=1e4+5;
struct DSU {
    int fa[N];
    void init(int n) {
        for (int i=1;i<=n;i++)
            fa[i]=i;
    }
    int find(int x) {
        if (x==fa[x])return x;
        return fa[x]=find(fa[x]);
    }
    bool add(int u,int v) {
        int fu=find(u),fv=find(v);
        if (fu==fv)return false;
        fa[fu]=fv;
        return true;
    }
}dsu[K];
struct node {int u,v,w,id;}e[M];
bool cmp(node e,node f){return e.w>f.w;}
int n,m,k,ans[M];
inline void solve() {
    cin>>n>>m>>k;
    for (int i=1;i<=k;i++) {dsu[i].init(n);}
    for (int i=1;i<=m;i++) {
        cin>>e[i].u>>e[i].v>>e[i].w;
        e[i].id=i;
    }
    sort(e+1,e+m+1,cmp);
    for (int i=1;i<=m;i++) {
        int u=e[i].u,v=e[i].v;
        if (dsu[k].find(u)==dsu[k].find(v)) {
            ans[e[i].id]=0;
            continue;
        }
        int l=1,r=k;
        while (l<r) {
            int mid=(l+r)/2;
            if (dsu[mid].find(u)==dsu[mid].find(v))l=mid+1;
            else r=mid;
        }
        dsu[l].add(u,v);
        ans[e[i].id]=l;
    }
    for (int i=1;i<=m;i++) {cout<<ans[i]<<endl;}
}
/*
0<=a_i+a_j
a_i-(-a_j)>=0
0>=-a_i+(-a_j)
0>=a_j-a_i

0>a_i+a_j
-1>=a_i+a_j
-1>=a_i-(-a_j)
*/
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}