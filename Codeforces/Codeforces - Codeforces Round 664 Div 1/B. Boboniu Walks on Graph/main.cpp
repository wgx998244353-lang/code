#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=2e5+5,K=15;
int n,m,k,ans[K][K],val[N],c[K],all_w,sum;
struct edge{int v,w;};
bool cmp(edge e,edge f){return e.w<f.w;}
vector<edge>Edge[N];
void dfs(int x) {
	if (x==k+1) {
		int w=0;
		for (int i=1;i<=k;i++)w^=ans[i][c[i]];
		if (w==all_w)sum++;
		return;
	}
	for (int i=1;i<=x;i++) {
		c[x]=i;
		dfs(x+1);
	}
}
inline void solve() {
	cin>>n>>m>>k;
	for (int i=1;i<=n;i++) {
		val[i]=rand();
		all_w^=val[i];
	}
	for (int i=1;i<=m;i++) {
		int u,v,w;
		cin>>u>>v>>w;
		Edge[u].push_back({v,w});
	}
	for (int i=1;i<=n;i++) {
		sort(Edge[i].begin(),Edge[i].end(),cmp);
		int len=(int)Edge[i].size();
		for (int j=0;j<len;j++)
			ans[len][j+1]^=val[Edge[i][j].v];
	}
	dfs(1);
	cout<<sum<<endl;
}
/*
如何判断是否完全相同？
要满足条件单次好像O(1)
字符串匹配都是O(len)的吧
而且还要无序？可以hash吗？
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