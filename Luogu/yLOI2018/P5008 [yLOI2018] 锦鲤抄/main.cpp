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
constexpr int N=6e5+5,M=2e6+5,W=1e3+5;
int n,m,k,a[N],g[N],h[N],vis[N],tot,cnt,scc[N],rd[N],w[W],vt[N],vd[N];
vector<int>e[N],f[N];
stack<int>sk;
struct node{int u,v;}eg[M];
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
			if (vd[sk.top()])vt[cnt]=1;
			f[cnt].push_back(a[sk.top()]);
			vis[sk.top()]=0;
			sk.pop();
		}
		scc[sk.top()]=cnt;
		if (vd[sk.top()])vt[cnt]=1;
		f[cnt].push_back(a[sk.top()]);
		vis[sk.top()]=0;
		sk.pop();
	}
}
inline void solve() {
	cin>>n>>m>>k;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		w[a[i]]++;
	}
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		if (u==v)vd[u]=1;
		e[u].push_back(v);
		eg[i]={u,v};
	}
	for (int i=1;i<=n;i++)
		if (!g[i])tar(i);
	for (int i=1;i<=n;i++)e[i].clear();
	for (int i=1;i<=m;i++) {
		int u=eg[i].u,v=eg[i].v;
		if (scc[u]==scc[v]) continue;
		e[scc[u]].push_back(scc[v]);
		rd[scc[v]]++;
		// cout<<scc[v]<<" "<<v<<endl;
	}
	for (int i=1;i<=cnt;i++)
		if (rd[i]==0&&!vt[i]) {
			sort(f[i].begin(),f[i].end());
			w[f[i][0]]--;
		}
	// cout<<"-----------------------------------"<<endl;
	int ans=0;
	for (int i=W-5;i>=1;i--) {
		// if (w[i])cout<<i<<" "<<w[i]<<endl;
		if (k>w[i]) {
			ans+=w[i]*i;
			k-=w[i];
		}
		else {
			ans+=k*i;
			break;
		}
	}
	cout<<ans<<endl;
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
	// T=read();
	while (T--){solve();}
	return 0;
}