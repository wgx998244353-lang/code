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
int s,t,ans,cur[N*2],dep[N*2];
struct edge {int v,cap,id;};
vector<edge>Edge[N*2];
void add_edge(int u,int v,int cap) {
    int id_u=(int)Edge[u].size(),id_v=(int)Edge[v].size();
    Edge[u].push_back({v,cap,id_v});
    Edge[v].push_back({u,0,id_u});
}
bool bfs() {
    for (int i=0;i<=n+m+3;i++)dep[i]=-1;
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
int dfs(int u,int sum) {
    if (u==t)return sum;
    for (int &i=cur[u];i<(int)Edge[u].size();i++) {
        int v=Edge[u][i].v,cap=Edge[u][i].cap;
        if (cap<=0||dep[v]!=dep[u]+1)continue;
        int val=dfs(v,min(sum,cap));
        if (val>0) {
            Edge[u][i].cap-=val;
            int id=Edge[u][i].id;
            Edge[v][id].cap+=val;
            return val;
        }
    }
    dep[u]=-1;
    return 0;
}
void init() {
    ans=0;
    for (int i=0;i<=n+m+3;i++) {
        d[i]=0;
        Edge[i].clear();
    }
}
inline void solve() {
    init();
    s=n+m+2;t=n+m+3;
    for (int i=1;i<=m;i++) {
        int val;
        cin>>val;
        d[n+i]+=val;
        d[n+m+1]-=val;
        add_edge(n+i,n+m+1,MAX-val);
    }
    for (int i=1;i<=n;i++) {
        int sum,val;
        cin>>sum>>val;
        add_edge(0,i,val);
        for (int j=1;j<=sum;j++) {
            int id,l,r;
            cin>>id>>l>>r;
            id++;
            d[i]+=l;
            d[n+id]-=l;
            add_edge(i,n+id,r-l);
        }
    }
    for (int i=0;i<=n+m+1;i++)
        if (d[i]>0)add_edge(i,t,d[i]);
        else if (d[i]<0)add_edge(s,i,-d[i]);
    add_edge(n+m+1,0,MAX);
    while (bfs()) {
        for (int i=0;i<=n+m+3;i++)cur[i]=0;
        while (dfs(s,1e18));
    }
    bool flag=false;
    for (int i=0;i<(int)Edge[s].size();i++)
        if (Edge[s][i].cap>0) {
            flag=true;
            break;
        }
    if (flag==true) {
        cout<<-1<<endl;
        cout<<endl;
        return;
    }
    s=0;t=n+m+1;
    int id=(int)Edge[t].size()-1;
    ans=Edge[s][Edge[t][id].id].cap;
    Edge[t][id].cap=0;
    Edge[s][Edge[t][id].id].cap=0;
    while (bfs()) {
        for (int i=0;i<=n+m+3;i++)cur[i]=0;
        while (int val=dfs(s,1e18))ans+=val;
    }
    cout<<ans<<endl;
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
    while (cin>>n>>m){solve();}
    return 0;
}