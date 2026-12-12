#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5;
int n;
int s,t,dep[N*2],cur[N*2];
struct edge {int v,cap,id;};
vector<edge>Edge[N*2];
void add_edge(int u,int v,int cap) {
	int id_u=(int)Edge[u].size(),id_v=(int)Edge[v].size();
	Edge[u].push_back({v,cap,id_v});
	Edge[v].push_back({u,0,id_u});
}
bool bfs() {
	for (int i=0;i<=n+N-4;i++)dep[i]=-1;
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
int dfs(int u,int val) {
	if (u==t)return val;
	for (int &i=cur[u];i<(int)Edge[u].size();i++) {
		int v=Edge[u][i].v,cap=Edge[u][i].cap;
		if (cap<=0||dep[v]!=dep[u]+1)continue;
		int sum=dfs(v,min(val,cap));
		if (sum) {
			Edge[u][i].cap-=sum;
			int id=Edge[u][i].id;
			Edge[v][id].cap+=sum;
			return sum;
		}
	}
	return 0;
}
inline void solve() {
	cin>>n;
	s=0;t=n+N-4;
	for(int i=1;i<=n;i++)add_edge(s,i,1);
	for(int i=1;i<=N-5;i++)add_edge(n+i,t,1);
	int ans=0;
	for(int i=1;i<=n;i++){
		int a,b;
		cin>>a>>b;
		add_edge(i,a+n,1);
		add_edge(i,b+n,1);
		while (bfs()) {
			for (int i=0;i<=n+N-4;i++)cur[i]=0;
			while (int val=dfs(s,1e18))ans+=val;
		}
		cout<<ans<<" ";
	}
	cout<<endl;
}
/*
*/
signed main() {
	freopen("cardd.in","r",stdin);
	freopen("bl.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}
