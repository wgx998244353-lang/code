#include<bits/stdc++.h>
using namespace std;
constexpr int N=1005;
int n,w[N],par[N];
vector<int>g[N];
int removed[N],vis[N],cur;
void solve(int start,int p) {
	vector<int> comp;
	queue<int> q;
	q.push(start);vis[start]=cur;
	while (!q.empty()) {
		int u=q.front();q.pop();
		comp.push_back(u);
		for (int v:g[u])if (!removed[v]&&vis[v]!=cur) {vis[v]=cur;q.push(v);}
	}
	int mn=comp[0];
	for (int u:comp)if (w[u]<w[mn])mn=u;
	par[mn]=p;
	removed[mn]=1;
	for (int v:g[mn])if (!removed[v]) {cur++;solve(v,mn);}
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	for (int i=1;i<=n;i++)cin>>w[i];
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cur=1;
	solve(1,0);
	for (int i=1;i<=n;i++)cout<<par[i]<<" ";
	cout<<endl;
	return 0;
}
