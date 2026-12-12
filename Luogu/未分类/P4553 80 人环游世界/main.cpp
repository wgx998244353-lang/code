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
constexpr int N=1000+5,MAX=1e18;
int n,m,d[N*2];
int s,t,ans,dis[N*2],vis[N*2],pre_v[N*2],pre_id[N];
struct edge {int v,cap,w,id;};
vector<edge>Edge[N*2];
void add_edge(int u,int v,int l_cap,int r_cap,int w) {
    int id_u=(int)Edge[u].size(),id_v=(int)Edge[v].size();
    int cap=r_cap-l_cap;
    d[u]-=l_cap;d[v]+=l_cap;
    Edge[u].push_back({v,cap,w,id_v});
    Edge[v].push_back({u,0,-w,id_u});
}
bool spfa() {
    for (int i=0;i<=n*2+4;i++) {
        dis[i]=1e18;
        vis[i]=0;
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
            pre_v[v]=u;pre_id[v]=i;
            q.push(v);
            vis[v]=1;
        }
    }
    if (dis[t]==(int)1e18)return false;
    return true;
}
void init() {
    ans=0;
    for (int i=0;i<=n*2+4;i++) {
        d[i]=0;
        Edge[i].clear();
    }
}
inline void solve() {
    init();
    cin>>n>>m;
    for (int i=1;i<=n;i++) {
        int val;
        cin>>val;
        add_edge(i,n+i,val,val,0);
        add_edge(0,i,0,m,0);
    }
    add_edge(n*2+1,0,0,m,0);
    for (int i=1;i<=n;i++)
        for (int j=i+1;j<=n;j++) {
            int val;
            cin>>val;
            if (val==-1)continue;
            add_edge(n+i,j,0,1e18,val);
        }
    for (int i=1;i<=n;i++)add_edge(n+i,n*2+2,0,m,0);
    add_edge(n*2+2,n*2+1,0,1e18,0);
    s=n*2+3;t=n*2+4;
    for (int i=0;i<=n*2+2;i++)
        if (d[i]>0)add_edge(s,i,0,d[i],0);
        else if (d[i]<0)add_edge(i,t,0,-d[i],0);
    while (spfa()) {
        int mn=1e18;
        for (int u=t;u!=s;u=pre_v[u])mn=min(mn,Edge[pre_v[u]][pre_id[u]].cap);
        for (int u=t;u!=s;u=pre_v[u]) {
            int v=pre_v[u],id=pre_id[u];
            Edge[v][id].cap-=mn;
            Edge[u][Edge[v][id].id].cap+=mn;
            ans+=mn*Edge[v][id].w;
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