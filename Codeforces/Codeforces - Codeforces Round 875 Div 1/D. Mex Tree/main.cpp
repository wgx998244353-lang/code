#include<bits/stdc++.h>
#define ll long long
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
constexpr int N=2e5+5,M=550+5;
int n,m,dp[M][2],sz[N];
vector<int>f[N][2];
vector<int>e[N];
inline void dfs(int u,int fa) {
	sz[u]=1;
	f[u][0].assign(2,1e9);
	f[u][1].assign(2,1e9);
	f[u][1][1]=f[u][0][1]=0;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa) continue;
		dfs(v,u);
		for (int j=0;j<=min(m,sz[u]);j++)
			for (int op=0;op<2;op++)
				dp[j][op]=f[u][op][j];
		f[u][0].assign(min(m,sz[u]+sz[v])+1,1e9);
		f[u][1].assign(min(m,sz[u]+sz[v])+1,1e9);
		for (int j=0;j<=min(m,sz[u]);j++)
			for (int k=0;k<=min(m,sz[v])&&j+k<=m;k++)
				for (int op=0;op<2;op++)
					f[u][op][j+k]=min(f[u][op][j+k],dp[j][op]+f[v][op][k]);
		sz[u]+=sz[v];
		f[v][0].clear();
		f[v][0].shrink_to_fit();
		f[v][1].clear();
		f[v][1].shrink_to_fit();
	}
	f[u][0][0]=f[u][1][0]=1e9;
	for (int i=1;i<=min(m,sz[u]);i++){
		f[u][0][0]=min(f[u][0][0],f[u][1][i]+(i+1)*i);
		f[u][1][0]=min(f[u][1][0],f[u][0][i]+(i+1)*i/2);
	}
}
inline void solve() {
	for (int i=1;i<=n;i++) {
		e[i].clear();
		e[i].shrink_to_fit();
	}
	cin>>n;
	m=(int)sqrtl(1.5*n);
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	cout<<(ll)(n+1)*n-min(f[1][0][0],f[1][1][0])<<endl;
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
	cin>>T;
	while (T--){solve();}
	return 0;
}