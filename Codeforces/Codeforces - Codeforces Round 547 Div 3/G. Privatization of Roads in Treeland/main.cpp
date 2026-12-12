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
int n,k,rd[N],col[N],ans;
bool ck(int x) {
    int sum=0;
    for (int i=1;i<=n;i++)
        if (rd[i]>x)sum++;
    if (sum>k)return false;
    return true;
}
vector<pii>e[N];
void dfs(int u,int fa,int col_) {
    int q=1;
    for (int i=0;i<e[u].size();i++) {
        int v=e[u][i].first,id=e[u][i].second;
        if (v==fa)continue;
        if (ans<rd[u])col[id]=abs(col_);
        else {
            if (q==col_)q++;
            col[id]=q;
            q++;
        }
        dfs(v,u,col[id]);
    }
}
inline void solve() {
    cin>>n>>k;
    for (int i=1;i<n;i++) {
        int u,v;
        cin>>u>>v;
        rd[u]++;rd[v]++;
        e[u].push_back({v,i});
        e[v].push_back({u,i});
    }
    int l=1,r=n;
    while (l<r) {
        int mid=(l+r)/2;
        if (!ck(mid))l=mid+1;
        else r=mid;
    }
    ans=l;
    cout<<ans<<endl;
    dfs(1,0,-1);
    for (int i=1;i<n;i++)cout<<col[i]<<" ";
    cout<<endl;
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