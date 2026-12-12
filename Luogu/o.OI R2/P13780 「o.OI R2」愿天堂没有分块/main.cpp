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
int n,q,a[N],t1,ans[N];
struct edge{int l,r,mex;}e[N*3];
struct node{int l,r,ans;};
struct segtree {
	node tree[N*4];
	node up(node l,node r) {
		node p={0,0,0};
		p.l=l.l;p.r=r.r;
		p.ans=min(l.ans,r.ans);
		return p;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].ans=0;
		if (l==r){return;}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		tree[p]=up(tree[p*2],tree[p*2+1]);
	}
	void modify(int p,int x,int val) {
		if (tree[p].l==tree[p].r) {
			tree[p].ans=max(tree[p].ans,val);
			return;
		}
		if (x<=tree[p*2].r)modify(p*2,x,val);
		else modify(p*2+1,x,val);
		tree[p]=up(tree[p*2],tree[p*2+1]);
	}
	node query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p];
		if (l<=tree[p*2].r&&tree[p*2+1].l<=r)return up(query(p*2,l,r),query(p*2+1,l,r));
		else if (l<=tree[p*2].r)return query(p*2,l,r);
		return query(p*2+1,l,r);
	}
	int query(int p,int k) {
		if (tree[p].l==tree[p].r) {
			if (tree[p].ans>=k)return tree[p].l;
			return -1;
		}
		if (tree[p*2].ans<k)return query(p*2,k);
		return max(tree[p*2].r,query(p*2+1,k));
	}
}seg;
struct xxx{int l,mex,id;};
vector<xxx>vt[N];
inline void solve() {
	t1=0;
	n=read();q=read();
	for (int i=1;i<=n;i++)a[i]=read();
	seg.build(1,0,n+3);
	seg.modify(1,0,n+3);
	for (int i=1;i<=n;i++) {
		seg.modify(1,a[i],i);
		int l=seg.query(1,0,a[i]).ans,r=i;
		if (l)e[++t1]={l,r,seg.query(1,l)+1};
		if (a[i]!=1)e[++t1]={i,i,1};
		else e[++t1]={i,i,2};
	}
	seg.build(1,0,n+3);
	seg.modify(1,0,n+3);
	for (int i=1;i<=n/2;i++)swap(a[i],a[n-i+1]);
	for (int i=1;i<=n;i++) {
		seg.modify(1,a[i],i);
		int l=seg.query(1,0,a[i]).ans,r=i;
		if (l)e[++t1]={n-r+1,n-l+1,seg.query(1,l)+1};
	}
	for (int i=1;i<=t1;i++)vt[e[i].r].push_back({e[i].l,e[i].mex,0});
	for (int i=1;i<=q;i++) {
		int l,r;
		l=read();r=read();
		vt[r].push_back({l,0,i});
	}
	seg.build(1,0,n+3);
	seg.modify(1,0,n+3);
	for (int i=1;i<=n;i++) {
		for (int j=0;j<(int)vt[i].size();j++) {
			int l=vt[i][j].l,mex=vt[i][j].mex,id=vt[i][j].id;
			if (id)continue;
			seg.modify(1,mex,l);
		}
		for (int j=0;j<(int)vt[i].size();j++) {
			int l=vt[i][j].l,mex=vt[i][j].mex,id=vt[i][j].id;
			if (!id)continue;
			ans[id]=seg.query(1,l)+1;
		}
	}
	for (int i=1;i<=q;i++) {
		write(ans[i]);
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
	while (T--){solve();}
	return 0;
}