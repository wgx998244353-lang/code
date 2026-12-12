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
int n,m,a[N];
struct node{int lt,rt,l,r,ans,tag;};
struct P_segtree{
	node tree[N<<5];
	int cnt,rt[N];
	void build(int &p,int l,int r) {
		if (!p)p=++cnt;
		tree[p].l=l;tree[p].r=r;
		if (l==r) {
			tree[p].ans=a[l];
			return;
		}
		int mid=(l+r)/2;
		build(tree[p].lt,l,mid);
		build(tree[p].rt,mid+1,r);
	}
	void modify(int &now_p,int last_p,int pos,int val) {
		now_p=++cnt;
		tree[now_p]=tree[last_p];
		if (tree[now_p].l==tree[now_p].r) {
			tree[now_p].ans=val;
			return;
		}
		if (pos<=tree[tree[now_p].lt].r)modify(tree[now_p].lt,tree[last_p].lt,pos,val);
		else modify(tree[now_p].rt,tree[last_p].rt,pos,val);
	}
	int query(int &now_p,int last_p,int pos) {
		if (!now_p)now_p=++cnt;
		tree[now_p]=tree[last_p];
		if (tree[now_p].l==tree[now_p].r)return tree[now_p].ans;
		if (pos<=tree[tree[now_p].lt].r)return query(tree[now_p].lt,tree[last_p].lt,pos);
		return query(tree[now_p].rt,tree[last_p].rt,pos);
	}
}P_seg;
inline void solve() {
	n=read(),m=read();
	for (int i=1;i<=n;i++) {cin>>a[i];}
	P_seg.build(P_seg.rt[0],1,n);
	for (int i=1;i<=m;i++) {
		int v,op,p,c;
		v=read();op=read();p=read();
		if (op==1) {
			c=read();
			P_seg.modify(P_seg.rt[i],P_seg.rt[v],p,c);
		}
		else {
			write(P_seg.query(P_seg.rt[i],P_seg.rt[v],p));
			putchar('\n');
		}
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