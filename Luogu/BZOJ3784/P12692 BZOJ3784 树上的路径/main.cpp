#include<bits/stdc++.h>
#define int long long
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
constexpr int N=5e4+5;
int n,m,rk[N],t1,st[N][21],d[N],log_2[N];
int get_ans(int id_1,int id_2) {
	if (rk[id_1]<rk[id_2])return id_1;
	return id_2;
}
int lca(int u,int v) {
	if (u==v)return u;
	u=rk[u];v=rk[v];
	if (u>v)swap(u,v);
	int l=u+1,r=v,lg_2=log_2[r-l+1];
	return get_ans(st[l][lg_2],st[r-(1ll<<lg_2)+1][lg_2]);
}
int dis(int u,int v) {
	int LCA=lca(u,v);
	return d[u]+d[v]-2*d[LCA];
}
struct node {int l,r,id_1,id_2;};
struct segtree {
	node tree[N*4];
	node merge(node a,node b) {
		node c={};
		c.l=a.l;c.r=b.r;
		int mx=-1e18;
		if (mx<dis(a.id_1,a.id_2)) {
			mx=dis(a.id_1,a.id_2);
			c.id_1=a.id_1;c.id_2=a.id_2;
		}
		if (mx<dis(b.id_1,b.id_2)) {
			mx=dis(b.id_1,b.id_2);
			c.id_1=b.id_1;c.id_2=b.id_2;
		}
		if (mx<dis(a.id_1,b.id_1)) {
			mx=dis(a.id_1,b.id_1);
			c.id_1=a.id_1;c.id_2=b.id_1;
		}
		if (mx<dis(a.id_1,b.id_2)) {
			mx=dis(a.id_1,b.id_2);
			c.id_1=a.id_1;c.id_2=b.id_2;
		}
		if (mx<dis(a.id_2,b.id_1)) {
			mx=dis(a.id_2,b.id_1);
			c.id_1=a.id_2;c.id_2=b.id_1;
		}
		if (mx<dis(a.id_2,b.id_2)) {
			mx=dis(a.id_2,b.id_2);
			c.id_1=a.id_2;c.id_2=b.id_2;
		}
		return c;
	}
	void up(int p) {
		tree[p]=merge(tree[p*2],tree[p*2+1]);
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		if (l==r) {
			tree[p].id_1=tree[p].id_2=l;
			return;
		}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	node query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p];
		if (l<=tree[p*2].r&&tree[p*2+1].l<=r)return merge(query(p*2,l,r),query(p*2+1,l,r));
		if (l<=tree[p*2].r)return query(p*2,l,r);
		return query(p*2+1,l,r);
	}
}seg;
struct edge{int v,w;};
vector<edge>e[N];
void dfs(int u,int fa) {
	rk[u]=++t1;
	st[rk[u]][0]=fa;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i].v,w=e[u][i].w;
		if (v==fa)continue;
		d[v]=d[u]+w;
		dfs(v,u);
	}
}
struct toge {
	int dis,id,x,l,r;
	bool operator < (const toge &a) const {
		return dis<a.dis;
	}
};
priority_queue<toge>pq;
void insert(int id,int l,int r) {
	node ans=seg.query(1,l,r);
	int L=ans.id_1,R=ans.id_2;
	if (dis(id,L)>dis(id,R))pq.push({dis(id,L),id,L,l,r});
	else pq.push({dis(id,R),id,R,l,r});
}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<n;i++) {
		int u,v,w;
		cin>>u>>v>>w;
		e[u].push_back({v,w});
		e[v].push_back({u,w});
	}
	for (int i=1;i<=n;i++)
		if (i!=1)log_2[i]=log_2[i/2]+1;
	dfs(1,0);
	for (int j=1;j<=20;j++) {
		for (int i=1;i+(1ll<<j)-1<=n;i++)
			st[i][j]=get_ans(st[i][j-1],st[i+(1ll<<(j-1))][j-1]);
	}
	seg.build(1,1,n);
	for (int i=1;i<n;i++) {
		insert(i,i+1,n);
	}
	for (int i=1;i<=m;i++) {
		toge qp=pq.top();
		pq.pop();
		cout<<qp.dis<<endl;
		if (qp.x!=qp.l)insert(qp.id,qp.l,qp.x-1);
		if (qp.x!=qp.r)insert(qp.id,qp.x+1,qp.r);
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