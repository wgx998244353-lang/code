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
int n,col[N],f[N][2][2],dp[N][2][2];
vector<int>e[N];
void dfs(int u,int fa) {
	for (int i=0;i<2;i++)
		for (int j=0;j<2;j++)
			f[u][i][j]=1e18;
	f[u][0][0]=f[u][1][0]=0;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		for (int j=0;j<2;j++)
			for (int k=0;k<2;k++) {
				dp[u][j][k]=f[u][j][k];
				f[u][j][k]=1e18;
			}
		for (int j=0;j<2;j++)
			for (int q=0;q<2;q++)
				for (int p=0;p<2;p++)
					f[u][j][q^p]=min(f[u][j][q^p],dp[u][j][q]+f[v][j][p]);
	}
	for (int i=0;i<2;i++)
		for (int j=0;j<2;j++) {
			dp[u][i][j]=f[u][i][j];
			f[u][i][j]=1e18;
		}
	//col[u]->col[u]
	f[u][col[u]][0]=min(dp[u][col[u]][0],dp[u][col[u]][1]+1);
	//col[u]^1->col[u] use 1,need 2
	f[u][col[u]][1]=min(dp[u][col[u]^1][0]+2,dp[u][col[u]^1][1]+1);
	//col[u]->col[u]^1 need 2
	f[u][col[u]^1][0]=min(dp[u][col[u]][0]+1,dp[u][col[u]][1]+2);
	//col[u]->col[u]^1 use 1,need 2
	f[u][col[u]^1][1]=min(dp[u][col[u]^1][0]+1,dp[u][col[u]^1][1]);
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>col[i];
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	cout<<min(f[1][1][0],f[1][1][1])<<endl;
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