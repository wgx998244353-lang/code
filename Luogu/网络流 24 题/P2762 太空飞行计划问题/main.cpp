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
constexpr int N=100+5;
int n,m,s,t,ans,cur[N*2],dep[N*2],vis[N*2];
struct edge {int v,cap,id;};
vector<edge>Edge[N*2];
void add_edge(int u,int v,int cap) {
    int id_u=(int)Edge[u].size(),id_v=(int)Edge[v].size();
    Edge[u].push_back({v,cap,id_v});
    Edge[v].push_back({u,0,id_u});
}
bool bfs() {
    for (int i=0;i<=n+m+1;i++)dep[i]=-1;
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
inline void solve() {
    cin>>n>>m;
    s=0;t=n+m+1;
    for (int i=1;i<=n;i++) {
        int val;
        cin>>val;
        ans+=val;
        add_edge(s,i,val);
        char tools[10000];
        memset(tools,0,sizeof tools);
        cin.getline(tools,10000);
        int ulen=0,tool;
        while (sscanf(tools+ulen,"%d",&tool)==1)//之前已经用scanf读完了赞助商同意支付该实验的费用
        {//tool是该实验所需仪器的其中一个
            add_edge(i,n+tool,1e18);
            //这一行，你可以将读进来的编号进行储存、处理，如连边。
            if (tool==0)
                ulen++;
            else {
                while (tool) {
                    tool/=10;
                    ulen++;
                }
            }
            ulen++;
        }
    }
    for (int i=1;i<=m;i++) {
        int val;
        cin>>val;
        add_edge(n+i,t,val);
    }
    while (bfs()) {
        for (int i=0;i<=n+m+1;i++)cur[i]=0;
        while (int val=dfs(s,1e18))ans-=val;
    }
    vector<int>ans_1,ans_2;
    queue<int>q;
    q.push(s);
    vis[s]=1;
    while (!q.empty()) {
        int u=q.front();
        if (u!=s&&u!=t) {
            if (u<=n)ans_1.push_back(u);
            else ans_2.push_back(u-n);
        }
        q.pop();
        for (int i=0;i<(int)Edge[u].size();i++) {
            int v=Edge[u][i].v,cap=Edge[u][i].cap;
            if (cap<=0||vis[v])continue;
            vis[v]=1;
            q.push(v);
        }
    }
    for (int i=0;i<(int)ans_1.size();i++)cout<<ans_1[i]<<" ";
    cout<<endl;
    for (int i=0;i<(int)ans_2.size();i++)cout<<ans_2[i]<<" ";
    cout<<endl;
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