#include<bits/stdc++.h>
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
constexpr int N=1e6+5;
struct node{int l,r,ans,tag;};
struct segtree {
	node tree[N*12];
	void add(int p,int s) {
		tree[p].ans+=s;
		tree[p].tag+=s;
	}
	void down(int p) {
		if (!tree[p].tag) {return;}
		add(p*2,tree[p].tag);
		add(p*2+1,tree[p].tag);
		tree[p].tag=0;
	}
	void up(int p) {
		tree[p].ans=tree[p*2].ans+tree[p*2+1].ans;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].ans=tree[p].tag=0;
		if (l==r) {return;}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify(int p,int l,int r,int s) {
		if (l>r)return;
		if (l<=tree[p].l&&tree[p].r<=r) {
			add(p,s);
			return;
		}
		down(p);
		if (l<=tree[p*2].r) {modify(p*2,l,r,s);}
		if (tree[p*2+1].l<=r) {modify(p*2+1,l,r,s);}
		up(p);
	}
	int query(int p,int l,int r) {
		if (l>r)return 0;
		if (l<=tree[p].l&&tree[p].r<=r) {return tree[p].ans;}
		down(p);
		int ans_=0;
		if (l<=tree[p*2].r) {ans_+=query(p*2,l,r);}
		if (tree[p*2+1].l<=r) {ans_+=query(p*2+1,l,r);}
		return ans_;
	}
}seg;
int n,m,a[N],ans[N];
struct edge{int r,id;};
vector<edge>e[N];
inline void solve() {
	for (int i=0;i<=(int)(1e6);i++)e[i].clear();
	for (int i=1;i<=m;i++)ans[i]=0;
	for (int i=1;i<=n;i++) {
		int l,r;
		l=read();r=read();
		e[l].push_back({r,0});
	}
	for (int id=1;id<=m;id++) {
		int k;
		k=read();
		for (int i=1;i<=k;i++) {cin>>a[i];}
		e[0].push_back({a[1],id});
		for (int i=1;i<k;i++) {e[a[i]].push_back({a[i+1],id});}
		e[a[k]].push_back({(int)(1e6)+1,id});
	}
	seg.build(1,1,(int)1e6);
	for (int i=(int)(1e6);i>=0;i--) {
		for (int j=0;j<(int)e[i].size();j++) {
			if (!e[i][j].id)continue;
			ans[e[i][j].id]+=seg.query(1,1,e[i][j].r-1);
		}
		for (int j=0;j<(int)e[i].size();j++) {
			if (e[i][j].id)continue;
			seg.modify(1,e[i][j].r,e[i][j].r,1);
		}
	}
	for (int i=1;i<=m;i++) {
		write(n-ans[i]);
		putchar('\n');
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
	while (cin>>n>>m){solve();}
	return 0;
}