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
constexpr int N=1e6+5;
int n,a[N],ans[N],K_sum;
vector<int>e[N];
void dfs(int u,int fa) {
	int son_sum=0;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		son_sum++;
	}
	if (!son_sum) {
		ans[u]=1;
		K_sum++;
		return;
	}
	ans[u]=-1e18;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		if (a[u]) {
			if (ans[u]==(int)-1e18)ans[u]=ans[v];
			else ans[u]=min(ans[u],ans[v]);
		}
		else {
			if (ans[u]==(int)-1e18)ans[u]=ans[v];
			else ans[u]+=ans[v];
		}
	}
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=2;i<=n;i++) {
		int u=i,v;
		cin>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	cout<<K_sum-ans[1]+1<<endl;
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