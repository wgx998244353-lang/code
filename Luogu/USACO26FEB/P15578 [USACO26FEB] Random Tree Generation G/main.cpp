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
constexpr int N=2e6+5;
int n,dp[N],sz[N],inv[N];
vector<int>e[N];
void dfs(int u,int fa) {
	sz[u]=1;
	dp[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
		dp[u]=mul(dp[u],dp[v]);
	}
	dp[u]=mul(dp[u],sz[u]);
}
void DFS(int u,int fa) {
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dp[v]=mul(mul(dp[u],inv[sz[v]]),n-sz[v]);
		DFS(v,u);
	}
}
inline void solve() {
	for (int i=1;i<=n;i++)e[i].clear();
	cin>>n;
	for (int i=1;i<=n;i++)inv[i]=qpow(i,mod-2);
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	DFS(1,0);
	int st=1;
	for (int i=1;i<=n;i++)st=mul(st,i);
	int sum=0;
	for (int i=1;i<=n;i++)sum=add(sum,mul(st,qpow(dp[i],mod-2)));
	int dt=1;
	for (int i=1;i<n;i++)dt=mul(dt,i);
	cout<<mul(sum,qpow(mul(st,dt),mod-2))<<endl;
}
/*
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}