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
constexpr int N=200+5;
int n,m,s,t,dep[N],cur[N];
struct edge {int v,cap,id;};
vector<edge>Edge[N];
void add_edge(int u,int v,int cap) {
    int id_u=(int)Edge[u].size(),id_v=(int)Edge[v].size();
    Edge[u].push_back({v,cap,id_v});
    Edge[v].push_back({u,0,id_u});
}
bool bfs() {
    for (int i=1;i<=n*2;i++)dep[i]=-1;
    queue<int>q;
    q.push(s);
    dep[s]=0;
    while (!q.empty()) {
        int u=q.front();
        q.pop();
        for (int i=0;i<(int)Edge[u].size();i++) {
            int v=Edge[u][i].v,cap=Edge[u][i].cap;
            if (cap<=0||dep[v]!=-1)continue;
            dep[v]=dep[u]+1;
            q.push(v);
        }
    }
    if (dep[t]==-1)return false;
    return true;
}
int dfs(int u,int val) {
    if (u==t)return val;
    for (int &i=cur[u];i<(int)Edge[u].size();i++) {
        int v=Edge[u][i].v,cap=Edge[u][i].cap;
        if (cap<=0||dep[v]!=dep[u]+1)continue;
        int sum=dfs(v,min(val,cap));
        if (sum) {
            Edge[u][i].cap-=sum;
            int id=Edge[u][i].id;
            Edge[v][id].cap+=sum;
            return sum;
        }
    }
    dep[u]=-1;
    return 0;
}
inline void solve() {
    cin>>n>>m>>s>>t;
    for (int i=1;i<=n;i++) {
        if (i==s||i==t)continue;
        add_edge(i,n+i,1);
        add_edge(n+i,i,1);
    }
    add_edge(s,n+s,1e18);
    add_edge(n+s,s,1e18);
    add_edge(n+t,t,1e18);
    add_edge(t,n+t,1e18);
    t+=n;
    for (int i=1;i<=m;i++) {
        int u,v;
        cin>>u>>v;
        add_edge(u+n,v,1e18);
        add_edge(v+n,u,1e18);
    }
    int ans=0;
    while (bfs()) {
        for (int i=1;i<=n*2;i++)cur[i]=0;
        while (int val=dfs(s,1e18))ans+=val;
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