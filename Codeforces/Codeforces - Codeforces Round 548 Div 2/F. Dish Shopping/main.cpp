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
		if (l<=tree[p].l&&tree[p].r<=r) {return tree[p].ans;}
		down(p);
		int ans_=0;
		if (l<=tree[p*2].r) {ans_+=query(p*2,l,r);}
		if (tree[p*2+1].l<=r) {ans_+=query(p*2+1,l,r);}
		return ans_;
	}
}seg1,seg2;
int n,m,p[N],s[N],b[N],inc[N],pref[N],ans[N];
struct edge{int x,y,id,s;}e[N*3],f[N*3];
bool cp1(edge e,edge f){return e.x<f.x;}
bool cp2(edge e,edge f){return e.y<f.y;}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {cin>>p[i];}
	for (int i=1;i<=n;i++) {cin>>s[i];}
	for (int i=1;i<=n;i++) {cin>>b[i];}
	for (int i=1;i<=m;i++) {cin>>inc[i];}
	for (int i=1;i<=m;i++) {cin>>pref[i];}
	for (int i=1;i<=n;i++) {
		e[i]={p[i],b[i]+p[i],0,1};
		f[i]={p[i],b[i]-p[i]+1,0,1};
		e[i+n]={s[i]+1,b[i]+p[i],0,-1};
		f[i+n]={s[i]+1,b[i]-p[i]+1,0,-1};
	}
	for (int i=1;i<=m;i++) {
		e[n*2+i]={inc[i],inc[i]+pref[i],i,0};
		f[n*2+i]={inc[i],pref[i]-inc[i],i,0};
	}
	sort(e+1,e+n*2+m+1,cp1);
	sort(f+1,f+n*2+m+1,cp1);
	int s_=1e18,id=0;
	for (int i=1;i<=n*2+m;i++) {
		if (e[i].x!=s_)id++;
		s_=e[i].x;
		e[i].x=id;
	}
	s_=1e18;id=0;
	for (int i=1;i<=n*2+m;i++) {
		if (f[i].x!=s_)id++;
		s_=f[i].x;
		f[i].x=id;
	}
	sort(e+1,e+n*2+m+1,cp2);
	sort(f+1,f+n*2+m+1,cp2);
	s_=1e18;id=0;
	for (int i=1;i<=n*2+m;i++) {
		if (e[i].y!=s_)id++;
		s_=e[i].y;
		e[i].y=id;
	}
	s_=1e18;id=0;
	for (int i=1;i<=n*2+m;i++) {
		if (f[i].y!=s_)id++;
		s_=f[i].y;
		f[i].y=id;
	}
	seg1.build(1,1,n*2+m);
	sort(e+1,e+n*2+m+1,cp1);
	for (int i=1;i<=n*2+m;i++) {
		int id_=i;
		while (id_<n*2+m&&e[i].x==e[id_+1].x) {id_++;}
		for (int j=i;j<=id_;j++) {
			if (e[j].id)continue;
			seg1.modify(1,e[j].y,e[j].y,e[j].s);
		}
		for (int j=i;j<=id_;j++) {
			if (!e[j].id)continue;
			ans[e[j].id]+=seg1.query(1,1,e[j].y);
		}
		i=id_;
	}
	seg2.build(1,1,n*2+m);
	sort(f+1,f+n*2+m+1,cp1);
	for (int i=1;i<=n*2+m;i++) {
		int id_=i;
		while (id_<n*2+m&&f[i].x==f[id_+1].x) {id_++;}
		for (int j=i;j<=id_;j++) {
			if (f[j].id)continue;
			seg2.modify(1,f[j].y,f[j].y,f[j].s);
		}
		for (int j=i;j<=id_;j++) {
			if (!f[j].id)continue;
			ans[f[j].id]-=seg2.query(1,1,f[j].y);
		}
		i=id_;
	}
	for (int i=1;i<=m;i++) {
		write(ans[i]);
		putchar(' ');
	}
	putchar('\n');
}
/*
s_i>=inc_j
b_i+p_i<=inc_j+pref_j
b_i-p_i>=pref_j-inc_j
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