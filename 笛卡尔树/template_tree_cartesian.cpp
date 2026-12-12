#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
constexpr int N=1e5+5;
int n,head[N],cnt=1;
struct edge{int to,nxt;}e[N<<1];
inline void add(int u,int v) {
	e[++cnt]={v,head[u]};head[u]=cnt;
	e[++cnt]={u,head[v]};head[v]=cnt;
}
int w[N],id[N],vis[N],dsu[N],par[N];
int find(int x){return dsu[x]==x?x:dsu[x]=find(dsu[x]);}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	memset(head,-1,sizeof(head));
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>w[i];
		id[i]=i;
	}
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		add(u,v);
	}
	sort(id+1,id+n+1,[](int x,int y){return w[x]>w[y];});
	for (int k=1;k<=n;k++) {
		int u=id[k];
		vis[u]=1;dsu[u]=u;
		for (int i=head[u];i!=-1;i=e[i].nxt) {
			int v=e[i].to;
			if (!vis[v])continue;
			int r=find(v);
			if (r==u)continue;
			par[r]=u;
			dsu[r]=u;
		}
	}
	for (int i=1;i<=n;i++)cout<<par[i]<<" ";
	cout<<endl;
	return 0;
}
