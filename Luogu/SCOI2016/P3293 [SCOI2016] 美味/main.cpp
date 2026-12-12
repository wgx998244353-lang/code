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
constexpr int N=2e5+5;
int n,m,a[N],maxn;
struct node{int lt,rt,ans;};
struct P_segtree{
	node tree[N*20];
	int cnt,root[N];
	void up(int p) {
		tree[p].ans=tree[tree[p].lt].ans+tree[tree[p].rt].ans;
	}
	void build(int &p,int l,int r) {
		if (!p)p=++cnt;
		if (l==r) {
			tree[p].ans=0;
			return;
		}
		int mid=(l+r)/2;
		build(tree[p].lt,l,mid);
		build(tree[p].rt,mid+1,r);
		up(p);
	}
	void modify(int &now_p,int last_p,int l,int r,int pos,int val) {
		now_p=++cnt;
		tree[now_p]=tree[last_p];
		if (l==r) {
			tree[now_p].ans+=val;
			return;
		}
		int mid=(l+r)/2;
		if (pos<=mid)modify(tree[now_p].lt,tree[last_p].lt,l,mid,pos,val);
		else modify(tree[now_p].rt,tree[last_p].rt,mid+1,r,pos,val);
		up(now_p);
	}
	int query(int l_p,int r_p,int l,int r,int L,int R) {
		if (L<=l&&r<=R)return tree[r_p].ans-tree[l_p].ans;
		int mid=(l+r)/2;
		int ans=0;
		if (L<=mid)ans+=query(tree[l_p].lt,tree[r_p].lt,l,mid,L,R);
		if (mid+1<=R)ans+=query(tree[l_p].rt,tree[r_p].rt,mid+1,r,L,R);
		return ans;
	}
	bool find(int p_l,int p_r,int l,int r) {
		l=max(l,0);r=min(r,maxn);
		if (l>r)return false;
		if (query(p_l,p_r,0,maxn,l,r)!=0)return true;
		return false;
	}
}P_seg;
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		maxn=max(maxn,a[i]);
	}
	P_seg.build(P_seg.root[0],0,maxn);
	for (int i=1;i<=n;i++)P_seg.modify(P_seg.root[i],P_seg.root[i-1],0,maxn,a[i],1);
	for (int i=1;i<=m;i++) {
		int b,x,l,r;
		cin>>b>>x>>l>>r;
		int ans=0;
		for (int j=20;j>=0;j--) {
			int w=(((b>>j)&1)^1)<<j;
			if (P_seg.find(P_seg.root[l-1],P_seg.root[r],ans+w-x,ans+w+(1ll<<j)-1-x))ans+=(((b>>j)&1)^1)<<j;
			else ans+=((b>>j)&1)<<j;
		}
		cout<<(ans^b)<<endl;
	}
}
/*
a[i]<l
r<a[i+1]
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}