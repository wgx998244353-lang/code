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
constexpr int N=2.5e5+5;
int n,k,q,target,g[N],h[N],sum,tot,vis[N],col[N],col_sz[N];
vector<int>e[N],a[N];
stack<int>sk;
void tar(int u) {
	g[u]=h[u]=++sum;
	sk.push(u);
	vis[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (!g[v]) {
			tar(v);
			h[u]=min(h[u],h[v]);
		}
		else if (vis[v]) {
			h[u]=min(h[u],g[v]);
		}
	}
	if (g[u]==h[u]) {
		tot++;
		while (!sk.empty()&&sk.top()!=u) {
			col[sk.top()]=tot;
			vis[sk.top()]=0;
			sk.pop();
		}
		if (!sk.empty()) {
			col[sk.top()]=tot;
			vis[sk.top()]=0;
			sk.pop();
		}
	}
}
inline void solve() {
	cin>>n>>k>>q>>target;
	for (int i=1;i<=k;i++) {
		a[i].resize(n+5);
		for (int j=1;j<=n;j++) {
			cin>>a[i][j];
		}
	}
	if (n<=500&&k<=500&&q<=500) {
		sum=tot=0;
		for (int i=1;i<=n;i++) {
			e[i].clear();
			vis[i]=0;
			g[i]=0;
			h[i]=0;
		}
		for (int i=1;i<=k;i++) {
			for (int j=1;j<=n;j++) {
				for (int k=1;k<j;k++)
					e[a[i][k]].emplace_back(a[i][j]);
			}
		}
		for (int i=1;i<=n;i++)
			if (!g[i])tar(i);
		// for (int i=1;i<=n;i++)cout<<col[i]<<" ";
		// cout<<endl;
		int dt=0;
		for (int i=1;i<=q;i++) {
			int id,l,r;
			cin>>id>>l>>r;
			if (target) {
				id=((id+dt)%k+1);
				l=min((l+dt)%n,(r+dt)%n)+1;
				r=max((l+dt)%n,(r+dt)%n)+1;
			}
			for (int j=1;j<=tot;j++)col_sz[j]=0;
			for (int j=l;j<=r;j++)
				col_sz[col[a[id][j]]]++;
			int ans=0;
			for (int j=1;j<=tot;j++)
				ans+=(col_sz[j]-1)*col_sz[j]/2;
			cout<<ans<<endl;
		}
		return;
	}
	if (k==1) {
		for (int i=1;i<=q;i++){cout<<0<<" ";}
		return;
	}
}
/*
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}