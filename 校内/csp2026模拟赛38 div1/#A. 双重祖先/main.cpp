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
struct node{int lt,rt,l,r,ans;};
struct P_segtree{
	node tree[N*40];
	int cnt,rt[N];
	void up(int p) {
		tree[p].ans=tree[tree[p].lt].ans+tree[tree[p].rt].ans;
	}
	void build(int &p,int l,int r) {
		if (!p)p=++cnt;
		tree[p].l=l;tree[p].r=r;
		tree[p].ans=0;
		if (l==r) {return;}
		int mid=(l+r)/2;
		build(tree[p].lt,l,mid);
		build(tree[p].rt,mid+1,r);
		up(p);
	}
	void modify(int &now_p,int last_p,int pos,int val) {
		now_p=++cnt;
		tree[now_p]=tree[last_p];
		if (tree[now_p].l==tree[now_p].r) {
			tree[now_p].ans+=val;
			return;
		}
		if (pos<=tree[tree[now_p].lt].r)modify(tree[now_p].lt,tree[last_p].lt,pos,val);
		else modify(tree[now_p].rt,tree[last_p].rt,pos,val);
		up(now_p);
	}
	int query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p].ans;
		int ans=0;
		if (l<=tree[tree[p].lt].r)ans+=query(tree[p].lt,l,r);
		if (tree[tree[p].rt].l<=r)ans+=query(tree[p].rt,l,r);
		return ans;
	}
}P_seg;
int n,t1,t2,L_1[N],R_1[N],L_2[N],R_2[N],dt[N],D[N];
vector<int>E_1[N],E_2[N];
void dfs_1(int u,int fa) {
	L_1[u]=R_1[u]=D[u]=++t1;
	for (int i=0;i<(int)E_1[u].size();i++) {
		int v=E_1[u][i];
		if (v==fa)continue;
		dfs_1(v,u);
		L_1[u]=min(L_1[u],L_1[v]);
		R_1[u]=max(R_1[u],R_1[v]);
	}
}
void dfs_2(int u,int fa) {
	L_2[u]=R_2[u]=++t2;
	dt[t2]=u;
	for (int i=0;i<(int)E_2[u].size();i++) {
		int v=E_2[u][i];
		if (v==fa)continue;
		dfs_2(v,u);
		L_2[u]=min(L_2[u],L_2[v]);
		R_2[u]=max(R_2[u],R_2[v]);
	}
}
inline void solve() {
	cin>>n;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		E_1[u].push_back(v);
		E_1[v].push_back(u);
	}
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		E_2[u].push_back(v);
		E_2[v].push_back(u);
	}
	dfs_1(1,0);
	dfs_2(1,0);
	P_seg.build(P_seg.rt[0],1,n);
	for (int i=1;i<=n;i++) {
		int u=dt[i];
		P_seg.modify(P_seg.rt[i],P_seg.rt[i-1],D[u],1);
	}
	int ans=0;
	for (int i=1;i<=n;i++) {
		int u=dt[i];
		ans+=P_seg.query(P_seg.rt[R_2[u]],L_1[u],R_1[u])-P_seg.query(P_seg.rt[L_2[u]-1],L_1[u],R_1[u]);
	}
	cout<<ans-n<<endl;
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