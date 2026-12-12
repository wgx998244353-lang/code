#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;;
constexpr int N=1e5+5;
constexpr int P_1=131,P_2=127;
constexpr int MOD_1=998244353,MOD_2=1e9+7;
int n,fa[N][21],d[N],p_1[N],p_2[N],at[N],id[N],t1;
vector<int>e[N],ans_;
struct Date {
	int sum_1,sum_2;
	Date operator + (const Date &a) const {
		return {(sum_1+a.sum_1)%MOD_1,(sum_2+a.sum_2)%MOD_2};
	}
	Date operator - (const Date &a) const {
		return {(sum_1-a.sum_1+MOD_1)%MOD_1,(sum_2-a.sum_2+MOD_2)%MOD_2};
	}
	bool operator == (const Date &a) const {
		return (sum_1==a.sum_1&&sum_2==a.sum_2);
	}
	bool operator != (const Date &a) const {
		return (sum_1!=a.sum_1||sum_2!=a.sum_2);
	}
}hsh[N];
struct node {
	int lt,rt,l,r;
	Date ans;
};
struct toge {int u,v,lca,lca_fa;};
struct P_segtree{
	node tree[N*40];
	int cnt,rt[N];
	toge lson(toge p) {return {tree[p.u].lt,tree[p.v].lt,tree[p.lca].lt,tree[p.lca_fa].lt};}
	toge rson(toge p) {return {tree[p.u].rt,tree[p.v].rt,tree[p.lca].rt,tree[p.lca_fa].rt};}
	Date ans(toge p) {return tree[p.u].ans+tree[p.v].ans-tree[p.lca].ans-tree[p.lca_fa].ans;}
	void up(int p) {
		tree[p].ans=tree[tree[p].lt].ans+tree[tree[p].rt].ans;
	}
	void build(int &p,int l,int r) {
		if (!p)p=++cnt;
		tree[p].l=l;tree[p].r=r;
		if (l==r) {
			tree[p].ans={0,0};
			return;
		}
		int mid=(l+r)/2;
		build(tree[p].lt,l,mid);
		build(tree[p].rt,mid+1,r);
		up(p);
	}
	void modify(int &now_p,int last_p,int pos) {
		now_p=++cnt;
		tree[now_p]=tree[last_p];
		if (tree[now_p].l==tree[now_p].r) {
			int id_=tree[now_p].l;
			tree[now_p].ans=tree[last_p].ans+Date{p_1[id_],p_2[id_]};
			return;
		}
		if (pos<=tree[tree[now_p].lt].r)modify(tree[now_p].lt,tree[last_p].lt,pos);
		else modify(tree[now_p].rt,tree[last_p].rt,pos);
		up(now_p);
	}
	void query(int l,int r,toge a,toge b,int k) {
		if (l==r) {
			ans_.push_back(l);
			return;
		}
		int mid=(l+r)/2;
		if (ans_.size()<k&&ans(lson(a))-ans(lson(b))!=Date{0ll,0ll})query(l,mid,lson(a),lson(b),k);
		if (ans_.size()<k&&ans(rson(a))-ans(rson(b))!=Date{0ll,0ll})query(mid+1,r,rson(a),rson(b),k);
	}
}P_seg;
void dfs(int u,int fa_) {
	id[u]=++t1;
	P_seg.modify(P_seg.rt[t1],P_seg.rt[id[fa_]],at[u]);
	d[u]=d[fa_]+1;
	fa[u][0]=fa_;
	for (int i=1;i<=20;i++)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		dfs(v,u);
	}
}
int lca(int u,int v) {
	if (u==v)return u;
	if (d[u]<d[v])swap(u,v);
	for (int i=20;i>=0;i--)
		if (d[fa[u][i]]>=d[v])
			u=fa[u][i];
	if (u==v)return u;
	for (int i=20;i>=0;i--)
		if (fa[u][i]!=fa[v][i]) {
			u=fa[u][i];
			v=fa[v][i];
		}
	return fa[u][0];
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>at[i];
	p_1[0]=p_2[0]=1;
	for (int i=1;i<=(int)1e5;i++) {
		p_1[i]=p_1[i-1]*P_1%MOD_1;
		p_2[i]=p_2[i-1]*P_2%MOD_2;
	}
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	P_seg.build(P_seg.rt[0],1,(int)1e5);
	dfs(1,0);
	int q;
	cin>>q;
	for (int i=1;i<=q;i++) {
		int u_1,v_1,u_2,v_2,k;
		cin>>u_1>>v_1>>u_2>>v_2>>k;
		int lca_1=lca(u_1,v_1),lca_2=lca(u_2,v_2);
		ans_.clear();
		P_seg.query(1,(int)1e5,{P_seg.rt[id[u_1]],P_seg.rt[id[v_1]],P_seg.rt[id[lca_1]],P_seg.rt[id[fa[lca_1][0]]]},{P_seg.rt[id[u_2]],P_seg.rt[id[v_2]],P_seg.rt[id[lca_2]],P_seg.rt[id[fa[lca_2][0]]]},k);
		cout<<(int)ans_.size()<<" ";
		for (int j=0;j<(int)ans_.size();j++)cout<<ans_[j]<<" ";
		cout<<endl;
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