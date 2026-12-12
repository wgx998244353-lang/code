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
constexpr int N=1e6+5;
int n,m,vis[N],col[N],s,t,dis[N];
vector<int>e[N];
void dfs(int u) {
	vis[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (vis[v]) {
			if (col[u]==col[v]) {s=u;t=v;}
			continue;
		}
		vis[v]=1;
		col[v]=col[u]^1;
		dfs(v);
	}
}
void bfs() {
	for (int i=1;i<=n;i++)vis[i]=0;
	for (int i=1;i<=n;i++)dis[i]=-1;
	queue<int>q;
	q.push(s);
	dis[s]=0;
	vis[s]=1;
	while (!q.empty()) {
		int u=q.front();
		q.pop();
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i];
			if (vis[v]||(u==s&&v==t)||col[u]==col[v])continue;
			vis[v]=1;
			dis[v]=dis[u]+1;
			q.push(v);
		}
	}
}
int q[N],t1;
void yl() {
	int u=t;
	while (dis[u]) {
		q[++t1]=u;
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i];
			if (dis[v]+1==dis[u]) {
				u=v;
				break;
			}
		}
	}
	q[++t1]=u;
}
inline void solve() {
	t1=0;
	s=t=0;
	for (int i=1;i<=n;i++) {
		e[i].clear();
		vis[i]=0;
	}
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i=1;i<=n;i++)
		if (!vis[i]) {
			col[i]=0;
			dfs(i);
			if (s)break;
		}
	if (!s) {
		cout<<-1<<endl;
		return;
	}
	bfs();
	yl();
	cout<<t1<<endl;
	for (int i=1;i<=t1;i++)cout<<q[i]<<" ";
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
	T=read();
	while (T--){solve();}
	return 0;
}