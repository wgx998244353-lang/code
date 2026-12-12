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
constexpr int N=1e6+5;
int n,m,q,ans[N];
struct edge{int id,l,r;};
vector<edge>e[N];
struct node{int ans,tag,l,r;};
struct segtree {
	node tree[N*4];
	void up(int p) {
		tree[p].ans=tree[p*2].ans+tree[p*2+1].ans;
	}
	void add(int p,int s) {
		tree[p].ans+=(tree[p].r-tree[p].l+1)*s;
		tree[p].tag+=s;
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
		if (l==r) {return;}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify(int p,int l,int r,int s) {
		if (l<=tree[p].l&&tree[p].r<=r) {
			add(p,s);
			return;
		}
		down(p);
		if (l<=tree[p*2].r)modify(p*2,l,r,s);
		if (tree[p*2+1].l<=r)modify(p*2+1,l,r,s);
		up(p);
	}
	int query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p].ans;
		down(p);
		int ans_=0;
		if (l<=tree[p*2].r)ans_+=query(p*2,l,r);
		if (tree[p*2+1].l<=r)ans_+=query(p*2+1,l,r);
		return ans_;
	}
}seg;
inline void solve() {
	cin>>n>>m>>q;
	seg.build(1,1,m);
	for (int i=1;i<=n;i++) {
		int l,r;
		cin>>l>>r;
		e[i].push_back({0,l,r});
	}
	for (int i=1;i<=q;i++) {
		int x,y,l,r;
		cin>>x>>y>>l>>r;
		e[x-1].push_back({-i,l,r});
		e[y].push_back({i,l,r});
	}
	for (int i=1;i<=n;i++) {
		for (int j=0;j<(int)e[i].size();j++) {
			int id_=e[i][j].id;
			if (id_)continue;
			int l=e[i][j].l,r=e[i][j].r;
			seg.modify(1,l,r,1);
		}
		for (int j=0;j<(int)e[i].size();j++) {
			int id_=e[i][j].id;
			if (!id_)continue;
			int id=abs(id_),op=-1,l=e[i][j].l,r=e[i][j].r;
			if (id_>0)op=1;
			ans[id]+=op*seg.query(1,l,r);
		}
	}
	for (int i=1;i<=q;i++)cout<<ans[i]<<endl;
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