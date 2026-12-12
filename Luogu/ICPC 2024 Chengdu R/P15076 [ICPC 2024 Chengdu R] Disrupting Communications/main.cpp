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
constexpr int N=1e5+5;
int n,q,fa[N][25],ans[N][25],d[N],f[N],dp[N];
vector<int>e[N],pre[N],suf[N];
void dfs(int u,int fa_) {
	f[u]=1;
	int len=(int)e[u].size();
	pre[u].resize(len+5);
	suf[u].resize(len+5);
	for (int i=0;i<len;i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		dfs(v,u);
		f[u]=mul(f[u],add(f[v],1ll));
	}
	for (int i=0;i<len;i++) {
		int v=e[u][i];
		if (v==fa_) {
			if (i!=0)pre[u][i]=pre[u][i-1];
			else pre[u][i]=1;
			continue;
		}
		if (i==0)pre[u][i]=add(f[v],1ll);
		else pre[u][i]=mul(pre[u][i-1],add(f[v],1ll));
	}
	for (int i=len-1;i>=0;i--) {
		int v=e[u][i];
		if (v==fa_) {
			if (i!=len-1)suf[u][i]=suf[u][i+1];
			else suf[u][i]=1;
			continue;
		}
		if (i==len-1)suf[u][i]=add(f[v],1ll);
		else suf[u][i]=mul(suf[u][i+1],add(f[v],1ll));
	}
}
void dfs_(int u,int fa_) {
	int len=(int)e[u].size();
	for (int i=0;i<len;i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		dp[v]=add(mul(dp[u],mul(i!=0?pre[u][i-1]:1,i!=len-1?suf[u][i+1]:1)),1ll);
		dfs_(v,u);
	}
}
void DFS(int u,int fa_) {
	d[u]=d[fa_]+1;
	fa[u][0]=fa_;
	ans[u][0]=f[u];
	for (int i=1;i<=20;i++) {
		fa[u][i]=fa[fa[u][i-1]][i-1];
		ans[u][i]=add(ans[u][i-1],ans[fa[u][i-1]][i-1]);
	}
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		DFS(v,u);
	}
}
int lca(int u,int v) {
	if (d[u]<d[v])swap(u,v);
	int ans_=0;
	for (int i=20;i>=0;i--)
		if (d[fa[u][i]]>=d[v]) {
			ans_=add(ans_,ans[u][i]);
			u=fa[u][i];
		}
	if (u==v)return add(ans_,mul(dp[u],f[u]));
	for (int i=20;i>=0;i--)
		if (fa[u][i]!=fa[v][i]) {
			ans_=add(ans_,add(ans[u][i],ans[v][i]));
			u=fa[u][i];
			v=fa[v][i];
		}
	int LCA=fa[u][0];
	return add(ans_,add(add(ans[u][0],ans[v][0]),mul(dp[LCA],f[LCA])));
}
inline void solve() {
	for (int i=1;i<=n;i++) {
		e[i].clear();
		pre[i].clear();
		suf[i].clear();
	}
	cin>>n>>q;
	for (int i=2;i<=n;i++) {
		int f;
		cin>>f;
		e[f].push_back(i);
		e[i].push_back(f);
	}
	dfs(1,0);
	dp[1]=1;
	dfs_(1,0);
	// for (int i=1;i<=n;i++)cout<<f[i]<<" ";
	// cout<<endl;
	// for (int i=1;i<=n;i++)cout<<dp[i]<<" ";
	// cout<<endl;
	DFS(1,0);
	for (int i=1;i<=q;i++) {
		int u,v;
		cin>>u>>v;
		cout<<lca(u,v)<<endl;
	}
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