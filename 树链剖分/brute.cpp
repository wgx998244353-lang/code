#include<bits/stdc++.h>
using namespace std;
constexpr int N=1005;
int n,m,rt,mod;
vector<int>g[N];
int fa[N],dep[N],val[N];
int tin[N],tout[N],tim;
void dfs(int u,int f) {
	fa[u]=f;dep[u]=dep[f]+1;tin[u]=++tim;
	for (int v:g[u])if (v!=f)dfs(v,u);
	tout[u]=tim;
}
// 把 u-v 路径上的点依次交给 f 处理
template<class F>
void onPath(int u,int v,F f) {
	while (dep[u]>dep[v]) {f(u);u=fa[u];}
	while (dep[v]>dep[u]) {f(v);v=fa[v];}
	while (u!=v) {f(u);f(v);u=fa[u];v=fa[v];}
	f(u);
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n>>m>>rt>>mod;
	for (int i=1;i<=n;i++)cin>>val[i];
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	tim=0;
	dfs(rt,0);
	for (int i=1;i<=m;i++) {
		int op,x,y,z;
		cin>>op;
		if (op==1) {
			cin>>x>>y>>z;
			onPath(x,y,[&](int u){val[u]=(val[u]+z)%mod;});
		} else if (op==2) {
			cin>>x>>y;
			long long s=0;
			onPath(x,y,[&](int u){s=(s+val[u])%mod;});
			cout<<s%mod<<endl;
		} else if (op==3) {
			cin>>x>>z;
			for (int v=1;v<=n;v++)if (tin[x]<=tin[v]&&tin[v]<=tout[x])val[v]=(val[v]+z)%mod;
		} else {
			cin>>x;
			long long s=0;
			for (int v=1;v<=n;v++)if (tin[x]<=tin[v]&&tin[v]<=tout[x])s=(s+val[v])%mod;
			cout<<s%mod<<endl;
		}
	}
	return 0;
}
