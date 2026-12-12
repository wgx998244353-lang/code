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
constexpr int N=2e5+5;
int n,m;
struct node{int lt,rt,ans;};
struct P_segtree {
	node tree[N*30];
	int root[N],sum;
	void up(int p) {
		tree[p].ans=min(tree[tree[p].lt].ans,tree[tree[p].rt].ans);
	}
	void build(int &p,int l,int r) {
		p=++sum;
		tree[p].ans=0;
		if (l==r)return;
		int mid=(l+r)/2;
		build(tree[p].lt,l,mid);
		build(tree[p].rt,mid+1,r);
		up(p);
	}
	void modify(int &now_p,int last_p,int l,int r,int x,int val) {
		now_p=++sum;
		tree[now_p]=tree[last_p];
		if (l==r) {
			tree[now_p].ans=max(tree[now_p].ans,val);
			return;
		}
		int mid=(l+r)/2;
		if (x<=mid)modify(tree[now_p].lt,tree[last_p].lt,l,mid,x,val);
		else modify(tree[now_p].rt,tree[last_p].rt,mid+1,r,x,val);
		up(now_p);
	}
	int query(int p,int l,int r,int k) {
		if (l==r) return l;
		int mid=(l+r)/2;
		if (tree[tree[p].lt].ans<k)return query(tree[p].lt,l,mid,k);
		return query(tree[p].rt,mid+1,r,k);
	}
}P_seg;
inline void solve() {
	cin>>n>>m;
	P_seg.build(P_seg.root[0],0,(int)(2e5));
	for (int i=1;i<=n;i++) {
		int a;
		cin>>a;
		P_seg.modify(P_seg.root[i],P_seg.root[i-1],0,(int)(2e5),a,i);
	}
	for (int i=1;i<=m;i++) {
		int l,r;
		cin>>l>>r;
		cout<<P_seg.query(P_seg.root[r],0,(int)(2e5),l)<<endl;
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