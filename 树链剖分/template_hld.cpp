#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5;
int n,m,rt,mod;
int head[N],cnt=1;
struct edge{int to,nxt;}e[N<<1];
inline void add(int u,int v) {
	e[++cnt]={v,head[u]};head[u]=cnt;
	e[++cnt]={u,head[v]};head[v]=cnt;
}
int a[N];
int fa[N],dep[N],sz[N],son[N];
void dfs1(int u,int f) {
	fa[u]=f;dep[u]=dep[f]+1;sz[u]=1;
	for (int i=head[u];i!=-1;i=e[i].nxt) {
		int v=e[i].to;
		if (v==f)continue;
		dfs1(v,u);
		sz[u]+=sz[v];
		if (sz[v]>sz[son[u]])son[u]=v;
	}
}
int top[N],dfn[N],rnk[N],tim;
void dfs2(int u,int t) {
	top[u]=t;dfn[u]=++tim;rnk[tim]=u;
	if (son[u])dfs2(son[u],t);
	for (int i=head[u];i!=-1;i=e[i].nxt) {
		int v=e[i].to;
		if (v==fa[u]||v==son[u])continue;
		dfs2(v,v);
	}
}
int sum[N<<2],tag[N<<2];
void build(int p,int l,int r) {
	if (l==r) {sum[p]=a[rnk[l]]%mod;return;}
	int mid=(l+r)>>1;
	build(p<<1,l,mid);build(p<<1|1,mid+1,r);
	sum[p]=(sum[p<<1]+sum[p<<1|1])%mod;
}
inline void pushdown(int p,int l,int r) {
	if (!tag[p])return;
	int mid=(l+r)>>1;
	sum[p<<1]=(sum[p<<1]+tag[p]*(mid-l+1))%mod;
	sum[p<<1|1]=(sum[p<<1|1]+tag[p]*(r-mid))%mod;
	tag[p<<1]=(tag[p<<1]+tag[p])%mod;
	tag[p<<1|1]=(tag[p<<1|1]+tag[p])%mod;
	tag[p]=0;
}
void modify(int p,int l,int r,int ql,int qr,int v) {
	if (ql<=l&&r<=qr) {
		sum[p]=(sum[p]+v*(r-l+1))%mod;
		tag[p]=(tag[p]+v)%mod;
		return;
	}
	pushdown(p,l,r);
	int mid=(l+r)>>1;
	if (ql<=mid)modify(p<<1,l,mid,ql,qr,v);
	if (qr>mid)modify(p<<1|1,mid+1,r,ql,qr,v);
	sum[p]=(sum[p<<1]+sum[p<<1|1])%mod;
}
int query(int p,int l,int r,int ql,int qr) {
	if (ql<=l&&r<=qr)return sum[p];
	pushdown(p,l,r);
	int mid=(l+r)>>1,ans=0;
	if (ql<=mid)ans=(ans+query(p<<1,l,mid,ql,qr))%mod;
	if (qr>mid)ans=(ans+query(p<<1|1,mid+1,r,ql,qr))%mod;
	return ans;
}
inline void pathAdd(int u,int v,int x) {
	while (top[u]!=top[v]) {
		if (dep[top[u]]<dep[top[v]])swap(u,v);
		modify(1,1,n,dfn[top[u]],dfn[u],x);
		u=fa[top[u]];
	}
	if (dep[u]>dep[v])swap(u,v);
	modify(1,1,n,dfn[u],dfn[v],x);
}
inline int pathSum(int u,int v) {
	int ans=0;
	while (top[u]!=top[v]) {
		if (dep[top[u]]<dep[top[v]])swap(u,v);
		ans=(ans+query(1,1,n,dfn[top[u]],dfn[u]))%mod;
		u=fa[top[u]];
	}
	if (dep[u]>dep[v])swap(u,v);
	ans=(ans+query(1,1,n,dfn[u],dfn[v]))%mod;
	return ans;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	memset(head,-1,sizeof(head));
	cin>>n>>m>>rt>>mod;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		add(u,v);
	}
	dfs1(rt,0);
	dfs2(rt,rt);
	build(1,1,n);
	for (int i=1;i<=m;i++) {
		int op,x,y,z;
		cin>>op;
		if (op==1) {cin>>x>>y>>z;pathAdd(x,y,z%mod);}
		else if (op==2) {cin>>x>>y;cout<<pathSum(x,y)%mod<<endl;}
		else if (op==3) {cin>>x>>z;modify(1,1,n,dfn[x],dfn[x]+sz[x]-1,z%mod);}
		else {cin>>x;cout<<query(1,1,n,dfn[x],dfn[x]+sz[x]-1)%mod<<endl;}
	}
	return 0;
}
