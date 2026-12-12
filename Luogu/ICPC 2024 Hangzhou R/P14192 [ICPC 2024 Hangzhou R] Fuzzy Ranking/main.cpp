#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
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
int n,kt,q,g[N],h[N],vis[N],t1,tot,scc[N];
vector<int>a[N],e[N],l[N],r[N],ans[N];
stack<int>sk;
void tar(int u) {
	sk.push(u);
	vis[u]=1;
	g[u]=h[u]=++t1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (!g[v]) {
			tar(v);
			h[u]=min(h[u],h[v]);
		}
		else if (vis[v])
			h[u]=min(h[u],g[v]);
	}
	if (g[u]==h[u]) {
		tot++;
		while (sk.top()!=u) {
			vis[sk.top()]=0;
			scc[sk.top()]=tot;
			sk.pop();
		}
		vis[sk.top()]=0;
		scc[sk.top()]=tot;
		sk.pop();
	}
}
int sq(int len) {return len*(len-1)/2;}
inline void solve() {
	for (int i=1;i<=n;i++)g[i]=h[i]=0;
	tot=t1=0;
	for (int i=1;i<=n;i++)e[i].clear();
	cin>>n>>kt>>q;
	for (int i=1;i<=kt;i++) {
		a[i].assign(n+5,0);
		for (int j=1;j<=n;j++) {
			cin>>a[i][j];
			if (j!=1)e[a[i][j]].push_back(a[i][j-1]);
		}
	}
	for (int i=1;i<=n;i++)
		if (!g[i])tar(i);
	for (int i=1;i<=kt;i++) {
		l[i].assign(n+5,0);
		r[i].assign(n+5,0);
		ans[i].assign(n+5,0);
		l[i][1]=1;
		for (int j=2;j<=n;j++) {
			if (scc[a[i][j]]!=scc[a[i][j-1]]) {
				r[i][j-1]=j-1;
				l[i][j]=j;
			}
		}
		r[i][n]=n;
		for (int j=1;j<=n;j++) {
			if (l[i][j]==j) {
				int sum=1;
				for (int k=j+1;k<=n;k++) {
					if (scc[a[i][k]]!=scc[a[i][j]])break;
					sum++;
					l[i][k]=j;
				}
				ans[i][j]=sq(sum);
			}
			if (r[i][j]==j) {
				for (int k=j-1;k>=1;k--) {
					if (scc[a[i][k]]!=scc[a[i][j]])break;
					r[i][k]=j;
				}
			}
			ans[i][j]+=ans[i][j-1];
		}
	}
	int ans_=0;
	for (int i=1;i<=q;i++) {
		int L,R,id;
		cin>>id>>L>>R;
		id=(id+ans_)%kt+1;
		L=(L+ans_)%n+1;
		R=(R+ans_)%n+1;
		if (l[id][R]<=r[id][L]) {
			ans_=sq(R-L+1);
			cout<<ans_<<endl;
			continue;
		}
		ans_=ans[id][l[id][R]-1]-ans[id][r[id][L]]+sq(r[id][L]-L+1)+sq(R-l[id][R]+1);
		cout<<ans_<<endl;
	}
}
/*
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