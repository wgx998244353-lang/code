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
int n,m,g[N],h[N],t1,vis[N],vq[N],vp[N],vd[N],dis[N],id_[N],dw[N];
struct edge{int v,w,id;};
vector<edge>e[N];
inline void dfs(int u,int ig){
	g[u]=h[u]=++t1;
	int q=0;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i].v,id=e[u][i].id;
		if(id==ig)continue;
		if(g[v])g[u]=min(g[u],h[v]);
		else{
			dfs(v,id);
			q++;
			if(h[u]<g[v]&&vp[u]&&vp[v]) {
				vis[u]=vis[v]=1;
				// cout<<u<<" "<<v<<endl;
				id_[u]=min(id_[u],id);
				id_[v]=min(id_[v],id);
			}
			g[u]=min(g[u],g[v]);
		}
	}
}
stack<int>sk,dk;
inline void DFS(int u) {
	vq[u]=1;
	sk.push(u);
	if (u==n||vp[u]) {
		dk=sk;
		while (!dk.empty()) {
			vp[dk.top()]=1;
			dk.pop();
		}
		return;
	}
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i].v;
		if (vq[v])continue;
		DFS(v);
	}
	sk.pop();
}
inline void solve() {
	cin>>n>>m;
	t1=0;
	for (int i=1;i<=n;i++) {
		e[i].clear();
		g[i]=h[i]=0;
		vd[i]=0;
		vq[i]=vp[i]=0;
		vis[i]=0;
		dis[i]=1e18;
		id_[i]=1e18;
		dw[i]=0;
	}
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back({v,1,i});
		e[v].push_back({u,1,i});
	}
	DFS(1);
	for (int i=1;i<=n;i++)
		if (!g[i])dfs(i,0);
	priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<pair<int,pii>> >pq;
	for (int i=1;i<=n;i++)
		if (vis[i]) {
			pq.push({0,{id_[i],i}});
			dis[i]=0;
			dw[i]=id_[i];
		}
	while(!pq.empty()){
		pair<int,pii> p=pq.top();
		pq.pop();
		int u=p.second.second,s=p.first,id=p.second.first;
		if(vd[u])continue;
		vd[u]=1;
		for(int i=0;i<e[u].size();i++){
			int v=e[u][i].v,w=e[u][i].w;
			if(dis[v]>s+w){
				dis[v]=s+w;
				dw[v]=id;
				pq.push({s+w,{id,v}});
			}
		}
	}
	int qbt;
	cin>>qbt;
	for (int i=1;i<=qbt;i++) {
		int x;
		cin>>x;
		if (!dw[x])cout<<-1<<" ";
		else cout<<dw[x]<<" ";
	}
	cout<<endl;
}
/*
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