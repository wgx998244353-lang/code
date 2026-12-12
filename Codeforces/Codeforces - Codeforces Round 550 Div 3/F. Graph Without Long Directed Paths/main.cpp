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
int n,m,col[N],d[N];
bool flag;
vector<pii>e[N];
void bfs(int x) {
    queue<int>q;
    q.push(x);
    while (!q.empty()) {
        int u=q.front();
        q.pop();
        for (int i=0;i<(int)e[u].size();i++) {
            int v=e[u][i].first;
            if (col[v]!=-1) {
                if (col[v]==col[u])flag=false;
                continue;
            }
            col[v]=col[u]^1;
            q.push(v);
        }
    }
}
inline void solve() {
    cin>>n>>m;
    for (int i=1;i<=n;i++) {
        e[i].clear();
        col[i]=-1;
    }
    for (int i=1;i<=m;i++) {
        int u,v;
        cin>>u>>v;
        e[u].emplace_back(v,i);
        e[v].emplace_back(u,-i);
    }
    flag=true;
    for (int i=1;i<=n;i++)
        if (col[i]==-1) {
            col[i]=0;
            bfs(i);
        }
    if (!flag) {
        cout<<"NO"<<endl;
        return;
    }
    for (int i=1;i<=n;i++)
        for (int j=0;j<(int)e[i].size();j++) {
            int id_=e[i][j].second;
            int id=abs(id_),op=0;
            if (id_<0)op=1;
            d[id]=col[i]^op;
        }
    cout<<"YES"<<endl;
    for (int i=1;i<=m;i++)cout<<d[i];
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