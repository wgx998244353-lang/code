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
constexpr int N=2e5+5;
int n,col[N],sum,col_sum[N],sz[N],son[N],fa[N],g[N],ans;
vector<int>e[N];
void dfs(int u) {
	sz[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		dfs(v);
		if (!son[u]||sz[son[u]]<sz[v])son[u]=v;
		sz[u]+=sz[v];
	}
}
void change(int u,int op) {
	if (op) {
		g[col_sum[col[u]]]--;
		col_sum[col[u]]--;
		if (!col_sum[col[u]])sum--;
		else g[col_sum[col[u]]]++;
	}
	else {
		if (!col_sum[col[u]])sum++;
		else g[col_sum[col[u]]]--;
		col_sum[col[u]]++;
		g[col_sum[col[u]]]++;
	}
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		change(v,op);
	}
}
void DFS(int u,int op) {
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v!=son[u])DFS(v,1);
	}
	if (son[u])DFS(son[u],0);
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v!=son[u])change(v,0);
	}
	if (!col_sum[col[u]])sum++;
	else g[col_sum[col[u]]]--;
	col_sum[col[u]]++;
	g[col_sum[col[u]]]++;
	// cout<<u<<" "<<sum<<" "<<col_sum[col[u]]<<endl;
	// cout<<g[col_sum[col[u]]]<<endl;
	if (g[col_sum[col[u]]]==sum)ans++;
	if (op)change(u,1);
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		int fa;
		cin>>col[i]>>fa;
		if (i!=1)e[fa].push_back(i);
	}
	dfs(1);
	DFS(1,0);
	cout<<ans<<endl;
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