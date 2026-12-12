#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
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
constexpr int N=1e6+5;
int n,m,d[N],g[N],h[N],vis[N],t1,tot,col[N],dp[N],ans[N];
struct edge{int u,v,op;}eg[N];
struct node{int v,op;};
vector<node>Edge[N];
vector<int>e[N],f[N];
unordered_map<int,int>mp[N];
stack<int>st;
void tar(int u) {
	g[u]=h[u]=++t1;
	vis[u]=1;
	st.push(u);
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
		++tot;
		while (st.top()!=u) {
			col[st.top()]=tot;
			f[tot].push_back(st.top());
			vis[st.top()]=0;
			st.pop();
		}
		col[st.top()]=tot;
		f[tot].push_back(st.top());
		vis[st.top()]=0;
		st.pop();
		int len=(int)f[tot].size();
		for (int i=len-1;i>=1;i--)
			if (mp[f[tot][i]][f[tot][i-1]]==1) {
				cout<<"No"<<endl;
				exit(0);
			}
	}
}
int text[N];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v,op;
		cin>>op>>u>>v;
		e[u].push_back(v);
		mp[u][v]=max(mp[u][v],op);
		eg[i]={u,v,op};
	}
	for (int i=1;i<=m;i++)
		if (eg[i].u==eg[i].v&&eg[i].op!=0) {
			cout<<"No"<<endl;
			exit(0);
		}
	for (int i=1;i<=n;i++)
		if (!g[i])tar(i);
	for (int i=1;i<=m;i++) {
		int u=col[eg[i].u],v=col[eg[i].v],op=eg[i].op;
		if (u==v)continue;
		Edge[u].push_back({v,op});
		d[v]++;
	}
	queue<int>q;
	for (int i=1;i<=tot;i++)
		if (!d[i]) {
			q.push(i);
			dp[i]=1;
		}
	while (!q.empty()) {
		int u=q.front();
		if (dp[u]>n) {
			cout<<"No"<<endl;
			exit(0);
		}
		q.pop();
		for (int i=0;i<(int)Edge[u].size();i++) {
			int v=Edge[u][i].v,w=Edge[u][i].op;
			d[v]--;
			dp[v]=max(dp[v],dp[u]+w);
			if (!d[v])q.push(v);
		}
	}
	for (int i=1;i<=tot;i++) {
		for (int j=0;j<(int)f[i].size();j++) {
			int id=f[i][j];
			ans[id]=dp[i];
		}
	}
	cout<<"Yes"<<endl;
	for (int i=1;i<=n;i++)cout<<ans[i]<<" ";
	cout<<endl;
}
/*
a[i]<l
r<a[i+1]
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}