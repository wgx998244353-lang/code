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
int n,m,vis[N],g[N],q[N],p[N],qt[N][26],t1,f1;
string s;
vector<int>e[N];
void dfs(int u,int fa) {
	qt[t1][s[u]-'a']++;
	vis[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (vis[v])continue;
		dfs(v,u);
	}
}
int C(int n,int m) {
	return q[n]*p[n-m]%mod*p[m]%mod;
}
int f[N][2];
inline void solve() {
	cin>>n>>m>>s;
	s=" "+s;
	q[0]=p[0]=1;
	for (int i=1;i<=n;i++) {
		q[i]=mul(q[i-1],i);
		p[i]=qpow(q[i],mod-2);
	}
	for (int i=1;i<=m;i++) {
		int a,b;
		cin>>a>>b;
		e[a].push_back(b);
		e[b].push_back(a);
	}
	int ans=1;
	f[0][0]=1;
	for (int i=1;i<=n;i++)
		if (!vis[i]) {
			f1=0;
			t1++;
			dfs(i,0);
			int dt=1,tot=0;
			for (int j=0;j<26;j++)tot+=qt[t1][j];
			for (int j=0;j<26;j++) {
				dt=mul(dt,C(tot,qt[t1][j]));
				if (qt[t1][j]>=2)f1=1;
				tot-=qt[t1][j];
			}
			if (!f1) {
				f[t1][0]=add(mul(f[t1-1][1],mul(dt,p[2])),mul(f[t1-1][0],mul(dt,p[2])));
				f[t1][1]=add(mul(f[t1-1][1],mul(dt,p[2])),mul(f[t1-1][0],mul(dt,p[2])));
			}
			else {
				ans=mul(ans,dt);
				f[t1][0]=f[t1-1][0];
				f[t1][1]=f[t1-1][1];
			}
		}
	if (ans!=1)cout<<mul(add(f[t1][0],f[t1][1]),ans)<<endl;
	else cout<<mul(f[t1][0],ans)<<endl;
}
/*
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