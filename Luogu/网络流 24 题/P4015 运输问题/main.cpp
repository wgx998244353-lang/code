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
int n,m,s,t,vis[N*2],dis[N*2],pre_v[N*2],pre_id[N*2];
struct edge {int v,cap,w,id;};
vector<edge>Edge[N*2];
void add_edge(int u,int v,int cap,int w) {
    int id_u=(int)Edge[u].size(),id_v=(int)Edge[v].size();
    Edge[u].push_back({v,cap,w,id_v});
    Edge[v].push_back({u,0,-w,id_u});
}
bool spfa() {
    for (int i=0;i<=n+m+1;i++) {
        vis[i]=0;
        dis[i]=1e18;
    }
    queue<int>q;
    q.push(s);
    dis[s]=0;vis[s]=1;
    while (!q.empty()) {
        int u=q.front();
        q.pop();
        vis[u]=0;
        for (int i=0;i<(int)Edge[u].size();i++) {
            int v=Edge[u][i].v,cap=Edge[u][i].cap,w=Edge[u][i].w;
            if (cap<=0||dis[v]<=dis[u]+w)continue;
            dis[v]=dis[u]+w;
            pre_v[v]=u;
            pre_id[v]=i;
            if (!vis[v]) {
                vis[v]=1;
                q.push(v);
            }
        }
    }
    if (dis[t]==(int)1e18)return false;
    return true;
}
int cap_m[N],cap_n[N],w[N][N];
void init() {
    for (int i=0;i<=n+m+1;i++)Edge[i].clear();
}
void work(int op) {
    init();
    for (int i=1;i<=m;i++)add_edge(0,i,cap_m[i],0);
    for (int i=1;i<=n;i++)add_edge(m+i,n+m+1,cap_n[i],0);
    for (int i=1;i<=m;i++)
        for (int j=1;j<=n;j++) {
            if (!op)add_edge(i,m+j,1e18,w[i][j]);
            else add_edge(i,m+j,1e18,-w[i][j]);
        }
    int ans=0;
    while (spfa()) {
        int mn=1e18;
        for (int u=t;u!=s;u=pre_v[u])mn=min(mn,Edge[pre_v[u]][pre_id[u]].cap);
        for (int u=t;u!=s;u=pre_v[u]) {
            ans+=mn*Edge[pre_v[u]][pre_id[u]].w;
            Edge[pre_v[u]][pre_id[u]].cap-=mn;
            Edge[u][Edge[pre_v[u]][pre_id[u]].id].cap+=mn;
        }
    }
    if (!op)cout<<ans<<endl;
    else cout<<-ans<<endl;
}
inline void solve() {
    cin>>m>>n;
    s=0;t=n+m+1;
    for (int i=1;i<=m;i++)cin>>cap_m[i];
    for (int i=1;i<=n;i++)cin>>cap_n[i];
    for (int i=1;i<=m;i++)
        for (int j=1;j<=n;j++)
            cin>>w[i][j];
    work(0);
    work(1);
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