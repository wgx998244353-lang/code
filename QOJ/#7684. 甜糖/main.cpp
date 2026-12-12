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
int n,kt,a[N],dp[N][2],f[N][2],ans;
vector<int>e[N];
void dfs(int u,int fa) {
	dp[u][0]=f[u][0]=dp[u][1]=f[u][1]=-1e18;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		int d[2]={dp[u][0],dp[u][1]};
		for (int j=0;j<2;j++) {
			d[j]=max(d[j],f[v][j]);
			for (int k=0;k<2;k++)
				d[j^k]=max(d[j^k],f[v][j]+dp[u][k]);
		}
		dp[u][0]=d[0];dp[u][1]=d[1];
	}
	int op=a[u]%2,w=a[u];
	f[u][op]=w;
	for (int i=0;i<2;i++)f[u][i^op]=max(f[u][i^op],dp[u][i]+w);
	if (f[u][kt%2]>=kt) {
		ans++;
		f[u][0]=f[u][1]=-1e18;
	}
}
inline void solve() {
	for (int i=1;i<=n;i++)e[i].clear();
	cin>>n>>kt;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	ans=0;
	if (kt==1) {
		for (int i=1;i<=n;i++)
			if (a[i]==1)ans++;
		cout<<ans<<endl;
		return;
	}
	dfs(1,0);
	cout<<ans<<endl;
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