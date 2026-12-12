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
int n,a[N],k[N],s[N],x[N],st[N];
struct node{int l,r,ans,tag;};
struct segtree {
	node tree[N*4];
	void up(int p) {
		tree[p].ans=tree[p*2].ans+tree[p*2+1].ans;
	}
	void update(int p,int val) {
		tree[p].ans=(tree[p].r-tree[p].l+1)*val;
		tree[p].tag=val;
	}
	void down(int p) {
		if (tree[p].tag==(int)-1e18)return;
		update(p*2,tree[p].tag);
		update(p*2+1,tree[p].tag);
		tree[p].tag=-1e18;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].tag=-1e18;
		if (l==r) {
			tree[p].ans=x[l];
			return;
		}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify_ass(int p,int l,int r,int val) {
		if (l<=tree[p].l&&tree[p].r<=r) {
			update(p,val);
			return;
		}
		down(p);
		if (l<=tree[p*2].r)modify_ass(p*2,l,r,val);
		if (tree[p*2+1].l<=r)modify_ass(p*2+1,l,r,val);
		up(p);
	}
	void modify_add(int p,int id,int val) {
		if (tree[p].l==tree[p].r) {
			tree[p].ans+=val;
			return;
		}
		down(p);
		if (id<=tree[p*2].r)modify_add(p*2,id,val);
		else modify_add(p*2+1,id,val);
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
int get_ans(int l,int r){return st[r]-st[l-1];}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<n;i++)cin>>k[i];
	for (int i=1;i<n;i++)s[i]=s[i-1]+k[i];
	for (int i=1;i<=n;i++)st[i]=st[i-1]+s[i-1];
	for (int i=1;i<=n;i++)x[i]=a[i]-s[i-1];
	seg.build(1,1,n);
	int q;
	cin>>q;
	while (q--) {
		char op;
		int id,val,l,r;
		cin>>op;
		if (op=='+') {
			cin>>id>>val;
			seg.modify_add(1,id,val);
			int sx=seg.query(1,id,id);
			int L=id,R=n;
			while (L<=R) {
				int mid=(L+R)/2;
				if (sx>=seg.query(1,mid,mid))L=mid+1;
				else R=mid-1;
			}
			seg.modify_ass(1,id,R,sx);
		}
		else {
			cin>>l>>r;
			cout<<seg.query(1,l,r)+get_ans(l,r)<<endl;
		}
	}
}
/*
 *s[i]=∑k[i]
 *a[i+1]<a[i]+k[i]
 *a[i+1]<a[i]+s[i]-s[i-1]->单调形式吗？
 *销项
 *x=a[i+1]-s[i]
 *x+s[i]<a[i]+s[i]-s[i-1]
 *x<a[i]-s[i-1]
 *x<(a[i]-s[i-1])
 *a[i+1]-s[i]<a[i]-s[i-1]
 *a[i+1]-∑j=1~i k[j]<a[i]-∑j=1~i-1 k[j]
 *a[i+1]-k[i]<a[i] ???
 *初始a[i+1]-k[i]<a[i]->a[i+1]-s[i]<a[i]-s[i-1]
 *
 *a[i+1]=a[i]+k[i]->a[i+1]-s[i]=a[i]-s[i-1]
 *x[i]=a[i]-s[i-1]
 *x[i+1]<x[i]
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}