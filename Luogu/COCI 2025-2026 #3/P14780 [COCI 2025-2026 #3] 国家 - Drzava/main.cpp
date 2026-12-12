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
constexpr int N=3000+5,M=4e5+5;
int n,siz[N],f[N][N],ans[N];
vector<int>e[N];
void dfs_Fi(int u,int fa) {
	siz[u]=1;f[u][0]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs_Fi(v,u);
		f[v][1]=add(f[v][1],1ll);
		for (int j=siz[u];j>=0;j--)
			for (int k=1;k<=siz[v];k++)
				f[u][j+k]=add(f[u][j+k],mul(f[u][j],f[v][k]));
		siz[u]+=siz[v];
	}
}
void dfs_Se(int u,int fa) {
	for (int i=1;i<=n;i++)ans[i]=add(ans[i],f[u][i-1]);
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		siz[u]-=siz[v];
		for (int j=0;j<=siz[u];j++)
			for (int k=siz[v];k>=1;k--)
				f[u][j+k]=red(f[u][j+k],mul(f[u][j],f[v][k]));
		f[u][1]++;
		f[v][1]--;
		for (int j=siz[v];j>=0;j--)
			for (int k=1;k<=siz[u];k++)
				f[v][j+k]=add(f[v][j+k],mul(f[v][j],f[u][k]));
		siz[v]+=siz[u];
		dfs_Se(v,u);
		siz[v]-=siz[u];
		for (int j=0;j<=siz[v];j++)
			for (int k=siz[u];k>=1;k--)
				f[v][j+k]=red(f[v][j+k],mul(f[v][j],f[u][k]));
		f[v][1]++;
		f[u][1]--;
		for (int j=siz[u];j>=0;j--)
			for (int k=1;k<=siz[v];k++)
				f[u][j+k]=add(f[u][j+k],mul(f[u][j],f[v][k]));
		siz[u]+=siz[v];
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
	dfs_Fi(1,0);
	dfs_Se(1,0);
	for (int i=1;i<=n;i++)cout<<ans[i]<<" ";
	cout<<endl;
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