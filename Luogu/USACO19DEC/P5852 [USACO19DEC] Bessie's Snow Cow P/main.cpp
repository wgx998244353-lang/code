#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int p=131,mod=998244353;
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
int n,q,id[N],R[N],tot,d[N];
struct node{int l,r,ans,tag;};
struct segtree {
	node tree[N*4];
	void up(int p) {
		tree[p].ans=tree[p*2].ans+tree[p*2+1].ans;
	}
	void add(int p,int val) {
		tree[p].ans+=val*(tree[p].r-tree[p].l+1);
		tree[p].tag+=val;
	}
	void down(int p) {
		if (!tree[p].tag)return;
		add(p*2,tree[p].tag);
		add(p*2+1,tree[p].tag);
		tree[p].tag=0;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].ans=tree[p].tag=0;
		if (l==r){return;}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify(int p,int l,int r,int val) {
		if (l<=tree[p].l&&tree[p].r<=r) {
			add(p,val);
			return;
		}
		down(p);
		if (l<=tree[p*2].r)modify(p*2,l,r,val);
		if (tree[p*2+1].l<=r)modify(p*2+1,l,r,val);
		up(p);
	}
	int query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p].ans;
		down(p);
		int ans=0;
		if (l<=tree[p*2].r)ans+=query(p*2,l,r);
		if (tree[p*2+1].l<=r)ans+=query(p*2+1,l,r);
		return ans;
	}
}seg;
vector<int>e[N];
void dfs(int u,int fa_) {
	R[u]=id[u]=++tot;
	d[tot]=u;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		dfs(v,u);
		R[u]=max(R[u],R[v]);
	}
}
set<int>st[N];
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1,0);
	seg.build(1,1,n);
	for (int i=1;i<=q;i++) {
		int op,x,c;
		cin>>op>>x;
		if (op==1) {
			cin>>c;
			auto it=st[c].upper_bound(id[x]);
			if (it!=st[c].begin()) {
				int id_=*prev(it);
				if (id_<=id[x]&&id[x]<=R[d[id_]])continue;
			}
			while (it!=st[c].end()&&*it<=R[x]) {
				int id_=*it;
				it=next(it);
				st[c].erase(id_);
				seg.modify(1,id_,R[d[id_]],-1);
			}
			st[c].insert(id[x]);
			// cout<<i<<endl;
			// if (i==13)cout<<id[x]<<" "<<R[x]<<" "<<st[c].size()<<endl;
			seg.modify(1,id[x],R[x],1);
		}
		else cout<<seg.query(1,id[x],R[x])<<endl;
	}
}
/*
a[i]<l
r<a[i+1]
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