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
struct node{int lt,rt,l,r,ans,tag;};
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
	int query(int r_p,int l_p,int x) {
		if (tree[r_p].l==tree[r_p].r)return tree[r_p].l;
		if (tree[tree[r_p].lt].ans-tree[tree[l_p].lt].ans>=x)return query(tree[r_p].lt,tree[l_p].lt,x);
		return query(tree[r_p].rt,tree[l_p].rt,x-(tree[tree[r_p].lt].ans-tree[tree[l_p].lt].ans));
	}
}P_seg;
int ans[N];
struct edge{int s,id,a;}e[N];
bool cmp(edge e,edge f){return e.s<f.s;}
bool cp1(edge e,edge f){return e.id<f.id;}
inline void solve() {
	n=read(),m=read();
	for (int i=1;i<=n;i++) {
		cin>>e[i].s;
		e[i].id=i;
	}
	sort(e+1,e+n+1,cmp);
	int g=0;
	for (int i=1;i<=n;i++) {
		if (i==1||e[i].s!=e[i-1].s)g++;
		e[i].a=g;
		ans[g]=e[i].s;
	}
	sort(e+1,e+n+1,cp1);
	P_seg.build(P_seg.rt[0],1,g);
	for (int i=1;i<=n;i++)P_seg.modify(P_seg.rt[i],P_seg.rt[i-1],e[i].a,1);
	for (int i=1;i<=m;i++) {
		int l,r,k;
		cin>>l>>r>>k;
		cout<<ans[P_seg.query(P_seg.rt[r],P_seg.rt[l-1],k)]<<endl;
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