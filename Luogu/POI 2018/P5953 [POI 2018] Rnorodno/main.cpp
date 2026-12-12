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
constexpr int N=3e3+5,M=1e5+5;
int n,m,K,ans[N][N],vis[N];
struct node{int l,r,mx,mn,tag;};
struct segtree {
	node tree[N<<2];
	inline void add(int p,int s) {
		tree[p].mx+=s;
		tree[p].mn+=s;
		tree[p].tag+=s;
	}
	inline void down(int p) {
		if (!tree[p].tag) {return;}
		add(p<<1,tree[p].tag);
		add(p<<1|1,tree[p].tag);
		tree[p].tag=0;
	}
	inline void up(int p) {
		tree[p].mx=max(tree[p<<1].mx,tree[p<<1|1].mx);
		tree[p].mn=min(tree[p<<1].mn,tree[p<<1|1].mn);
	}
	inline void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].mx=tree[p].mn=tree[p].tag=0;
		if (l==r) {return;}
		int mid=(l+r)/2;
		build(p<<1,l,mid);
		build(p<<1|1,mid+1,r);
		up(p);
	}
	inline void modify_(int p,int id,int op) {
		if (!tree[p].mx) {
			if (op) {
				ans[id][tree[p].l]--;
				ans[id][tree[p].r+1]++;
			}
			else {
				ans[id][tree[p].l]++;
				ans[id][tree[p].r+1]--;
			}
			return;
		}
		down(p);
		if (!tree[p<<1].mn)modify_(p<<1,id,op);
		if (!tree[p<<1|1].mn)modify_(p<<1|1,id,op);
	}
	inline void modify(int p,int l,int r,int s,int id) {
		if (l>r)return;
		if (l<=tree[p].l&&tree[p].r<=r) {
			if (s>0) {
				if (!tree[p].mn)modify_(p,id,0);
				add(p,s);
			}
			else {
				add(p,s);
				if (!tree[p].mn)modify_(p,id,1);
			}
			return;
		}
		down(p);
		if (l<=tree[p<<1].r) {modify(p<<1,l,r,s,id);}
		if (tree[p<<1|1].l<=r) {modify(p<<1|1,l,r,s,id);}
		up(p);
	}
}seg;
vector<pii>e[M];
vector<int>add_[N],red_[N],od;
inline void solve() {
	n=read();m=read();K=read();
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++) {
			int a=read();
			e[a].emplace_back(i,j);
		}
	seg.build(1,1,m+1);
	for (int i=1;i<=(int)1e5;i++) {
		if (!e[i].size())continue;
		for (int j=0;j<(int)e[i].size();j++) {
			int l=e[i][j].first,y=e[i][j].second;
			int r=min(l+K-1,n);
			add_[l].emplace_back(y);
			if (!vis[l]) {
				vis[l]=1;
				od.emplace_back(l);
			}
			red_[r+1].emplace_back(y);
			if (!vis[r+1]) {
				vis[r+1]=1;
				od.emplace_back(r+1);
			}
		}
		sort(od.begin(),od.end());
		for (int j=0;j<(int)od.size();j++) {
			int id=od[j];
			vis[id]=0;
			for (int k=0;k<(int)add_[id].size();k++) {
				int l=add_[id][k],r=min(l+K-1,m);
				seg.modify(1,l,r,1,id);
			}
			add_[id].clear();
			for (int k=0;k<(int)red_[id].size();k++) {
				int l=red_[id][k],r=min(l+K-1,m);
				seg.modify(1,l,r,-1,id);
			}
			red_[id].clear();
		}
		od.clear();
	}
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++)
			ans[i][j]+=ans[i-1][j]+ans[i][j-1]-ans[i-1][j-1];
	int mx=0,ans_=0;
	for (int i=K;i<=n;i++)
		for (int j=K;j<=m;j++) {
			mx=max(mx,ans[i][j]);
			ans_+=ans[i][j];
		}
	write(mx);
	putchar(' ');
	write(ans_);
	putchar('\n');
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