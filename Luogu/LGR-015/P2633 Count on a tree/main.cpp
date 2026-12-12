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
constexpr int N=1e5+5;
int n,m,a[N],id[N],t1,dep[N],fa[N][25],val[N];
struct toget{int s,id;}tos[N];
bool cmp(toget at,toget bt){return at.s<bt.s;}
struct node{int lt,rt,ans;};
struct P_segtree{
	node tree[N<<5];
	int cnt,rt[N];
	void up(int p) {
		tree[p].ans=tree[tree[p].lt].ans+tree[tree[p].rt].ans;
	}
	void build(int &p,int l,int r) {
		if (!p)p=++cnt;
		if (l==r) {
			tree[p].ans=0;
			return;
		}
		int mid=(l+r)/2;
		build(tree[p].lt,l,mid);
		build(tree[p].rt,mid+1,r);
		up(p);
	}
	void modify(int &now_p,int last_p,int l,int r,int pos,int val) {
		now_p=++cnt;
		tree[now_p]=tree[last_p];
		if (l==r) {
			tree[now_p].ans+=val;
			return;
		}
		int mid=(l+r)/2;
		if (pos<=mid)modify(tree[now_p].lt,tree[last_p].lt,l,mid,pos,val);
		else modify(tree[now_p].rt,tree[last_p].rt,mid+1,r,pos,val);
		up(now_p);
	}
	int query(int Fi_l_p,int Fi_r_p,int Se_l_p,int Se_r_p,int l,int r,int sum) {
	    if (l==r)return l;
		int mid=(l+r)/2;
		int Fi_l_lt=tree[Fi_l_p].lt,Fi_l_rt=tree[Fi_l_p].rt;
		int Fi_r_lt=tree[Fi_r_p].lt,Fi_r_rt=tree[Fi_r_p].rt;
		int Se_l_lt=tree[Se_l_p].lt,Se_l_rt=tree[Se_l_p].rt;
		int Se_r_lt=tree[Se_r_p].lt,Se_r_rt=tree[Se_r_p].rt;
		int Fi_lt_ans=tree[Fi_r_lt].ans-tree[Fi_l_lt].ans,Se_lt_ans=tree[Se_r_lt].ans-tree[Se_l_lt].ans;
		int Fi_rt_ans=tree[Fi_r_rt].ans-tree[Fi_l_rt].ans,Se_rt_ans=tree[Se_r_rt].ans-tree[Se_l_rt].ans;
		if (sum<=Fi_lt_ans+Se_lt_ans)return query(Fi_l_lt,Fi_r_lt,Se_l_lt,Se_r_lt,l,mid,sum);
		return query(Fi_l_rt,Fi_r_rt,Se_l_rt,Se_r_rt,mid+1,r,sum-(Fi_lt_ans+Se_lt_ans));
	}
}P_seg;
vector<int>Edge[N];
pii lca(int u,int v) {
	if (dep[u]<dep[v])swap(u,v);
	for (int i=20;i>=0;i--)
		if (dep[fa[u][i]]>=dep[v])
			u=fa[u][i];
	if (u==v)return {u,fa[u][0]};
	for (int i=20;i>=0;i--)
		if (fa[u][i]!=fa[v][i]) {
			u=fa[u][i];
			v=fa[v][i];
		}
	return {fa[u][1],fa[u][0]};
}
void dfs(int u,int fa_) {
	dep[u]=dep[fa_]+1;
	fa[u][0]=fa_;
	for (int i=1;i<=20;i++)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	id[u]=++t1;
	P_seg.modify(P_seg.rt[id[u]],P_seg.rt[id[fa_]],1,n,a[u],1);
	for (int i=0;i<(int)Edge[u].size();i++) {
		int v=Edge[u][i];
		if (v==fa_)continue;
		dfs(v,u);
	}
}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {
		cin>>tos[i].s;
		tos[i].id=i;
	}
	sort(tos+1,tos+n+1,cmp);
	a[tos[1].id]=1;
	for (int i=2;i<=n;i++)
		if (tos[i].s==tos[i-1].s)a[tos[i].id]=a[tos[i-1].id];
		else a[tos[i].id]=a[tos[i-1].id]+1;
	for (int i=1;i<=n;i++)val[a[tos[i].id]]=tos[i].s;
	P_seg.build(P_seg.rt[0],1,n);
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		Edge[u].push_back(v);
		Edge[v].push_back(u);
	}
	dfs(1,0);
	int last=0;
	for (int i=1;i<=m;i++) {
		int u,v,k;
		cin>>u>>v>>k;
		u^=last;
		pii toge=lca(u,v);
		int ans=val[P_seg.query(P_seg.rt[id[toge.first]],P_seg.rt[id[u]],P_seg.rt[id[toge.second]],P_seg.rt[id[v]],1,n,k)];
		cout<<ans<<endl;
		last=ans;
	}
}
/*
a[i]<l
r<a[i+1]
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}