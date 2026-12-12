#include<bits/stdc++.h>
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
constexpr int N=1e5+5;
int n,a[N*2],fa[N*2],other[N*2],g[N*2],h[N*2],vis[N*2],tot,cnt,scc[N*2];
pii d[N];
vector<int>yt[N*2],e[N*2];
void dfs(int u,int fa_) {
	fa[u]=fa_;
	for (int i=0;i<(int)yt[u].size();i++) {
		int v=yt[u][i];
		if (v==fa_)continue;
		dfs(v,u);
	}
}
stack<int>sk;
void tar(int u) {
	sk.push(u);
	vis[u]=1;
	g[u]=h[u]=++tot;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (!g[v]) {
			tar(v);
			h[u]=min(h[u],h[v]);
		}
		else if (vis[v])
			h[u]=min(h[u],g[v]);
	}
	if (g[u]==h[u]) {
		cnt++;
		while (sk.top()!=u) {
			scc[sk.top()]=cnt;
			vis[sk.top()]=0;
			sk.pop();
		}
		scc[sk.top()]=cnt;
		vis[sk.top()]=0;
		sk.pop();
	}
}
bool work(int x) {
	dfs(x,0);
	for (int i=1;i<=n*2;i++)e[i].clear();
	e[other[x]].push_back(x);
	for (int i=1;i<=n*2;i++) {
		if (fa[i]) {
			e[i].push_back(fa[i]);
			e[other[fa[i]]].push_back(other[i]);
		}
	}
	tot=0;
	for (int i=1;i<=n*2;i++)g[i]=h[i]=vis[i]=0;
	for (int i=1;i<=n*2;i++)
		if (!g[i])tar(i);
	for (int i=1;i<=n;i++) {
		int at=d[i].first,bt=d[i].second;
		if (scc[at]==scc[bt])return false;
	}
	for (int i=1;i<=n;i++) {
		int at=d[i].first,bt=d[i].second;
		if (scc[at]<scc[bt])cout<<at<<" ";
		else cout<<bt<<" ";
	}
	cout<<endl;
	return true;
}
inline void solve() {
	for (int i=1;i<=n*2;i++)yt[i].clear();
	cin>>n;
	for (int i=1;i<=n;i++)d[i].first=d[i].second=0;
	for (int i=1;i<=n*2;i++) {
		cin>>a[i];
		if (!d[a[i]].first)d[a[i]].first=i;
		else d[a[i]].second=i;
	}
	for (int i=1;i<=n;i++) {
		int at=d[i].first,bt=d[i].second;
		other[at]=bt;
		other[bt]=at;
	}
	for (int i=1;i<n*2;i++) {
		int u,v;
		cin>>u>>v;
		yt[u].push_back(v);
		yt[v].push_back(u);
	}
	if (!work(d[1].first)&&!work(d[1].second))cout<<-1<<endl;
}
/*
1 2 1 0 1 2 1 2 1 0
1 2 1 0 -1 0 -1 0 -1 -2
1 2 3 2 1 2 1 2 1 0
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}