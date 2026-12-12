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
constexpr int N=1e5+5,W=50+5;
int n,m,dis[N][W],vis[N][W];
struct edge{int v,w;};
vector<edge>e[N];
inline void solve() {
    cin>>n>>m;
    for (int i=1;i<=m;i++) {
        int u,v,w;
        cin>>u>>v>>w;
        e[u].push_back({v,w});
        e[v].push_back({u,w});
    }
    priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<>>pq;
    for (int i=1;i<=n;i++)
        for (int j=0;j<=50;j++)
            dis[i][j]=1e18;
    pq.push({0,{1,0}});
    dis[1][0]=0;
    while (!pq.empty()) {
        pair<int,pii>qp=pq.top();
        pq.pop();
        int u=qp.second.first,wu=qp.second.second,s=qp.first;
        // cout<<u<<" "<<wu<<" "<<s<<endl;
        if (vis[u][wu])continue;
        vis[u][wu]=1;
        for (int i=0;i<(int)e[u].size();i++) {
            int v=e[u][i].v,w=e[u][i].w;
            // cout<<v<<" "<<s+w*w+2*w*wu<<endl;
            if (wu&&dis[v][0]>s+w*w+2*w*wu) {
                dis[v][0]=s+w*w+2*w*wu;
                pq.push({dis[v][0],{v,0}});
            }
            if (!wu&&dis[v][w]>s+w*w) {
                dis[v][w]=s+w*w;
                pq.push({dis[v][w],{v,w}});
            }
        }
    }
    for (int i=1;i<=n;i++) {
        if (dis[i][0]==(int)1e18)cout<<-1<<" ";
        else cout<<dis[i][0]<<" ";
    }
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