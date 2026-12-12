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
constexpr int N=1000+5,M=1e4+5;
int k,n,m,sum[N],d[N],vis[N];
vector<int>e[N];
void dfs(int u,int s) {
	vis[u]=1;
	sum[u]+=s;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (vis[v])continue;
		dfs(v,s);
	}
}
inline void solve() {
	cin>>k>>n>>m;
	for (int i=1;i<=k;i++) {
		int x;
		cin>>x;
		d[x]++;
	}
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
	}
	for (int i=1;i<=n;i++) {
		for (int j=1;j<=n;j++)vis[j]=0;
		dfs(i,d[i]);
	}
	int ans=0;
	for (int i=1;i<=n;i++)
		if (sum[i]==k)ans++;
	cout<<ans<<endl;
}
/*
0000000 0
0000001 1
0000010 2
0000011 3
0000100 4
0000111 5
0000110 6

0001000 7 0 5
0001111 8
0001110 9
0010000 10
0011111 11
0011110 12
*/
signed main() {
	freopen("picnic.in","r",stdin);
	freopen("picnic.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}