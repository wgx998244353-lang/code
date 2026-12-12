#include<bits/stdc++.h>
#define ll long long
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
constexpr int N=2e5+5;
int n,son[N],fa[N],sz[N],anc[N],id[N],rk[N],t1,dev[N],col[N],vis[N];
struct edge{int v,w;};
vector<edge>e[N];
void Fi_dfs(int u,int fa_) {
	fa[u]=fa_;
	sz[u]=1;
	int mx=-1e9;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i].v,w=e[u][i].w;
		if (v==fa_) continue;
		Fi_dfs(v,u);
		dev[v]=w;
		sz[u]+=sz[v];
		if (mx<sz[v]) {
			mx=sz[v];
			son[u]=v;
		}
	}
}
void Se_dfs(int u,int anc_) {
	anc[u]=anc_;id[u]=++t1;rk[t1]=u;
	if (son[u]!=0)Se_dfs(son[u],anc_);
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i].v,w=e[u][i].w;
		if (v==fa[u]||v==son[u]) continue;
		Se_dfs(v,v);
	}
}
struct node{int sum,tag;ll ans_tol,ans;};
struct segtree {
	node tree[N*4];
	void up(int p) {
		tree[p].ans_tol=tree[p*2].ans_tol+tree[p*2+1].ans_tol;
		tree[p].ans=tree[p*2].ans+tree[p*2+1].ans;
		tree[p].sum=tree[p*2].sum+tree[p*2+1].sum;
	}
	void update(int p,int l,int r) {
		tree[p].ans=tree[p].ans_tol-tree[p].ans;
		int sum_tol=r-l+1;
		tree[p].sum=sum_tol-tree[p].sum;
		tree[p].tag^=1;
	}
	void down(int p,int l,int r) {
		if (!tree[p].tag)return;
		int mid=(l+r)/2;
		update(p*2,l,mid);
		update(p*2+1,mid+1,r);
		tree[p].tag=0;
	}
	void build(int p,int l,int r) {
		tree[p].ans=tree[p].sum=0;
		tree[p].tag=0;
		if (l==r) {
			if (l==1) {
				tree[p].ans=dev[rk[l]];
				tree[p].sum=1;
			}
			tree[p].ans_tol=dev[rk[l]];
			return;
		}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify(int p,int l,int r,int L,int R) {
		if (l<=L&&R<=r) {
			update(p,L,R);
			return;
		}
		down(p,L,R);
		int mid=(L+R)/2;
		if (l<=mid)modify(p*2,l,r,L,mid);
		if (mid+1<=r)modify(p*2+1,l,r,mid+1,R);
		up(p);
	}
}seg;
vector<int>ans_;
void dfs(int u) {
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i].v,id_=e[u][i].w;
		if (v==fa[u]||!col[v])continue;
		dfs(v);
		if (!vis[v]) {
			vis[v]=vis[u]=1;
			ans_.push_back(id_);
		}
	}
}
inline void solve() {
	cin>>n;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back({v,i});
		e[v].push_back({u,i});
	}
	Fi_dfs(1,0);
	Se_dfs(1,1);
	seg.build(1,1,n);
	ll ans=0;
	int sum=1;
	while (true) {
		int op,u;
		cin>>op;
		if (op==3||op==0)return;
		if (op==1) {
			cin>>u;
			sum++;col[u]=1;
			while (u) {
				seg.modify(1,id[anc[u]],id[u],1,n);
				u=fa[anc[u]];
			}
			if (seg.tree[1].sum*2!=sum)ans=0;
			else ans=seg.tree[1].ans;
			cout<<ans<<endl;
			cout.flush();
		}
		else {
			if (!ans) {
				cout<<ans<<endl;
				cout.flush();
			}
			else {
				for (int i=1;i<=n;i++)vis[i]=0;
				ans_.clear();
				dfs(1);
				cout<<ans_.size()<<" ";
				sort(ans_.begin(),ans_.end());
				for (int i=0;i<(int)ans_.size();i++)cout<<ans_[i]<<" ";
				cout<<endl;
				cout.flush();
			}
		}
	}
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