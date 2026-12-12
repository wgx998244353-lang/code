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
constexpr int N=1e6+5;
int n,sum[N],dp[N][2],f[N][2],sum_y;
vector<int>e[N];
void dfs(int u,int fa) {
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		dp[u][0]=add(dp[u][0],add(dp[v][0],sum[v]));
		dp[u][1]=add(dp[u][1],add(dp[v][1],add(mul(dp[v][0],2),sum[v])));
		sum[u]+=sum[v];
	}
	if (e[u].size()==1) {
		sum[u]++;
		sum_y++;
	}
}
void DFS(int u,int fa) {
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		f[v][0]=add(red(f[u][0],sum[v]),sum_y-sum[v]);
		f[v][1]=add(add(add(dp[v][1],red(f[u][1],add(add(dp[v][1],mul(dp[v][0],2)),sum[v]))),mul(2,red(f[u][0],add(dp[v][0],sum[v])))),sum_y-sum[v]);
		DFS(v,u);
	}
}
inline void solve() {
	cin>>n;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	f[1][0]=dp[1][0];
	f[1][1]=dp[1][1];
	DFS(1,0);
	int ans=0;
	for (int i=1;i<=n;i++)
		if ((int)e[i].size()==1)
			ans=add(ans,f[i][1]);
	cout<<mul(ans,qpow(2,mod-2))<<endl;
}
/*
a[i]<l
r<a[i+1]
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