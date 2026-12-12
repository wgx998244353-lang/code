#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1048573;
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
inline int lcm(int a,int b) {return a/gcd(a,b)*b;}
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
int n,f[N],dp[N];
struct edge{int h,p,c,id;}e[N];
bool cmp(edge e,edge f) {return e.h<f.h;}
bool cp1(edge e,edge f) {return e.id<f.id;}
struct node{int l,r,ans,tag;};
struct segtree {
	node tree[N*4];
	void up(int p) {
		tree[p].ans=max(tree[p*2].ans,tree[p*2+1].ans);
	}
	void down(int p) {
		if (!tree[p].tag)return;
		tree[p*2].ans+=tree[p].tag;
		tree[p*2].tag+=tree[p].tag;
		tree[p*2+1].ans+=tree[p].tag;
		tree[p*2+1].tag+=tree[p].tag;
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
	void modify(int p,int x,int val) {
		if (tree[p].l==tree[p].r) {
			tree[p].ans=max(tree[p].ans,val);
			tree[p].tag=0;
			return;
		}
		down(p);
		if (x<=tree[p*2].r)modify(p*2,x,val);
		else modify(p*2+1,x,val);
		up(p);
	}
	void modify_(int p,int l,int r,int val) {
		if (l<=tree[p].l&&tree[p].r<=r) {
			tree[p].ans+=val;
			tree[p].tag+=val;
			return;
		}
		down(p);
		if (l<=tree[p*2].r)modify_(p*2,l,r,val);
		if (tree[p*2+1].l<=r)modify_(p*2+1,l,r,val);
		up(p);
	}
	int query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p].ans;
		down(p);
		int ans=-1e18;
		if (l<=tree[p*2].r)ans=max(ans,query(p*2,l,r));
		if (tree[p*2+1].l<=r)ans=max(ans,query(p*2+1,l,r));
		return ans;
	}
}seg;
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>e[i].h>>e[i].p>>e[i].c;
		e[i].id=i;
	}
	sort(e+1,e+n+1,cmp);
	int qt=-1e18,dt=0;
	for (int i=1;i<=n;i++) {
		int pt=e[i].h;
		if (pt==qt)e[i].h=dt;
		else e[i].h=dt+1;
		qt=pt;dt=e[i].h;
	}
	sort(e+1,e+n+1,cp1);
	seg.build(1,1,n);
	for (int i=1;i<=n;i++) {
		f[i]=seg.query(1,1,e[i].h)+e[i].p;
		seg.modify_(1,1,e[i].h,-e[i].c);
		seg.modify(1,e[i].h,f[i]);
	}
	seg.build(1,1,n);
	for (int i=n;i>=1;i--) {
		dp[i]=seg.query(1,1,e[i].h)+e[i].p;
		seg.modify_(1,1,e[i].h,-e[i].c);
		seg.modify(1,e[i].h,dp[i]);
	}
	int ans=0;
	for (int i=1;i<=n;i++)ans=max(ans,f[i]+dp[i]-e[i].p);
	cout<<ans<<endl;
}
/*
100

280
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