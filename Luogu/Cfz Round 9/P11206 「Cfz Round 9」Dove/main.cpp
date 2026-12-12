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
constexpr int N=1e5+5;
int n,d[N],ans[N],mx,fa_[N],vis[N],dt[N];
vector<int>e[N],f[N];
void dfs(int u,int fa) {
	fa_[u]=fa;
	d[u]=d[fa]+1;
	mx=max(mx,d[u]);
	f[d[u]].push_back(u);
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
		dt[u]++;
	}
}
inline void solve() {
	mx=0;
	for (int i=1;i<=n;i++) {
		e[i].clear();
		f[i].clear();
		ans[i]=d[i]=dt[i]=fa_[i]=vis[i]=0;
	}
	cin>>n;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	int l=1,r=n;
	queue<int>q;
	for (int i=1;i<=n;i++)
		if (!dt[i]) {q.push(i);}
	while (!q.empty()) {
		int u=q.front();
		q.pop();
		if (!vis[u]) {
			ans[u]=r--;
			vis[u]=1;
		}
		if (fa_[u]&&!vis[fa_[u]]) {
			ans[fa_[u]]=l++;
			vis[fa_[u]]=1;
		}
		if (fa_[u]&&fa_[fa_[u]]&&!vis[fa_[fa_[u]]]) {
			ans[fa_[fa_[u]]]=r--;
			vis[fa_[fa_[u]]]=1;
		}
		if (fa_[u]&&fa_[u]==fa_[fa_[u]]) {
			dt[fa_[fa_[u]]]--;
			if (!dt[fa_[fa_[u]]])q.push(fa_[fa_[u]]);
		}
	}
	for (int i=1;i<=n;i++)cout<<ans[i]<<" ";
	cout<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}