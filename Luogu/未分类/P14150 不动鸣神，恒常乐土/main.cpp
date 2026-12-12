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
void write(long long x)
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
constexpr int N=1e6+5,K=15;
int n,m,k,a[N];
bool vis[N];
long long f[N][K][2];
vector<int>e[N];
void dfs(int u,int fa) {
	vis[u]=true;
	for (int i=0;i<=k;i++)f[u][i][0]=f[u][i][1]=0;
	f[u][0][1]=a[u];
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		f[u][k][0]=f[u][k][0]+f[v][k][0];
		for (int j=k-1;j>=0;j--) {
			f[u][j+1][0]=max(f[u][j+1][0],f[u][j][0]+f[v][0][1]);
			f[u][j][0]=max(f[u][j][0],f[u][j][0]+f[v][k][0]);
		}
	}
	long long ans=0;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		ans+=f[v][k-1][0];
	}
	f[u][0][1]=max(f[u][0][1],ans+a[u]);
}
inline void solve() {
	n=read();m=read();k=read();
	for (int i=1;i<=n;i++) {a[i]=read();}
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	long long ans=0;
	for (int i=1;i<=n;i++)
		if (!vis[i]) {
			dfs(i,0);
			ans+=max(f[i][0][1],f[i][k][0]);
		}
	write(ans);
	putchar('\n');
}
/*
20-5
011011
011110
110110
111100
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