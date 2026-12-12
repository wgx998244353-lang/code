#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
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
constexpr int N=5e5+5;
int n,op[N],fa[N][21],dep[N],f[N],lef[N],vis[N],id[N],tot;
vector<int>e[N],ft[N];
bool cmp(int a,int b) {return id[a]<id[b];}
int find(int x) {
	if (x==f[x])return x;
	return f[x]=find(f[x]);
}
void dfs(int u,int fa_) {
	id[u]=++tot;
	fa[u][0]=fa_;
	dep[u]=dep[fa_]+1;
	for (int i=1;i<=20;i++)fa[u][i]=fa[fa[u][i-1]][i-1];
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		dfs(v,u);
	}
}
int lca(int u,int v) {
	if (dep[u]<dep[v])swap(u,v);
	for (int i=20;i>=0;i--)
		if (dep[fa[u][i]]>=dep[v])
			u=fa[u][i];
	if (u==v)return u;
	for (int i=20;i>=0;i--)
		if (fa[u][i]!=fa[v][i]) {
			u=fa[u][i];
			v=fa[v][i];
		}
	return fa[u][0];
}
void DFS(int u,int fa_) {
	int lf=lef[u];
	if (op[u]&&lf) {
		int fu=find(u),fv=find(lf);
		if (fu!=fv) {
			vis[u]=vis[lf]=1;
			f[fu]=fv;
			lf=lef[lef[u]];
		}
	}
	if (!op[u])lf=u;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		lef[v]=lf;
		DFS(v,u);
	}
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		char c;
		cin>>c;
		if (c=='(')op[i]=0;
		else op[i]=1;
	}
	for (int i=1;i<=n;i++)f[i]=i;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	DFS(1,0);
	for (int i=1;i<=n;i++)
		if (vis[i]&&vis[fa[i][0]]&&op[i]!=op[fa[i][0]]) {
			int fu=find(i),fv=find(fa[i][0]);
			if (fu!=fv)f[fu]=fv;
		}
	int ans=0;
	for (int i=1;i<=n;i++)ft[find(i)].push_back(i);
	for (int i=1;i<=n;i++)
		if (ft[i].size()>1) {
			sort(ft[i].begin(),ft[i].end(),cmp);
			int s=1;
			for (int j=1;j<(int)ft[i].size();j++)
				s+=dep[ft[i][j]]-dep[lca(ft[i][j-1],ft[i][j])];
			ans=max(ans,s);
		}
	cout<<ans<<endl;
}
/*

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