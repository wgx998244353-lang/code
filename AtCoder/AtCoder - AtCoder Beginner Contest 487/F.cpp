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
int n,k,a[N],dp[N][2];
vector<int>Edge[N];
void dfs(int u,int fa) {
	dp[u][0]=dp[u][1]=1e18;
	int dt=0,son_sum=0;
	vector<int>vt;
	for (int i=0;i<(int)Edge[u].size();i++) {
		int v=Edge[u][i];
		if (v==fa)continue;
		dfs(v,u);
		son_sum++;
		dt+=dp[v][0];
		vt.push_back(dp[v][1]-dp[v][0]);
	}
	sort(vt.begin(),vt.end());
	int dtq=0;
	for (int i=son_sum;i>=0;i--) {
		if (i!=son_sum)dtq+=vt[son_sum-i-1];
		// if (u==2)cout<<i<<" "<<i<<" "<<dt+dtq+(i+k-1)/k*a[u]<<endl;
		dp[u][0]=min(dp[u][0],dt+dtq+(i+k-1)/k*a[u]);
		dp[u][1]=min(dp[u][1],dt+dtq+(i/k+1)*a[u]);
	}
}
inline void solve() {
	cin>>n>>k;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		Edge[u].push_back(v);
		Edge[v].push_back(u);
	}
	for (int i=1;i<=n;i++)cin>>a[i];
	dfs(1,0);
	// cout<<dp[2][0]<<endl;
	cout<<dp[1][0]<<endl;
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