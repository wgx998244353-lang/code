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
constexpr int N=3000+5;
int n,f[N][N],dp[N][N],ans[N],sz[N];
vector<int>e[N];
void dfs(int u,int fa) {
	for (int i=0;i<=n;i++)f[u][i]=0;
	sz[u]=0;
	f[u][0]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		for (int j=0;j<=sz[u];j++) {
			dp[u][j]=f[u][j];
			f[u][j]=0;
		}
		for (int j=0;j<=sz[u];j++)
			for (int k=0;k<=sz[v];k++)
				f[u][j+k]=add(f[u][j+k],mul(dp[u][j],f[v][k]));
		sz[u]+=sz[v];
	}
	f[u][1]=add(f[u][1],1);
	sz[u]++;
}
inline void solve() {
	n=read();
	for (int i=1;i<n;i++) {
		int u,v;
		u=read();v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i=1;i<=n;i++) {
		dfs(i,0);
		for (int j=0;j<n;j++)
			ans[j+1]=add(ans[j+1],red(f[i][j],j==1));
	}
	for (int i=1;i<=n;i++) {
		write(ans[i]);
		putchar(' ');
	}
	putchar('\n');
}
/*
109
218
219
*/
signed main() {
	freopen("empire.in","r",stdin);
	freopen("empire.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}