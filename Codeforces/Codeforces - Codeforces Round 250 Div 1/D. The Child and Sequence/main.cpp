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
int n,m,a[N];
struct node{int l,r,ans_max,ans_total;};
struct segtree {
	node tree[N*4];
	void up(int p) {
		tree[p].ans_total=tree[p*2].ans_total+tree[p*2+1].ans_total;
		tree[p].ans_max=max(tree[p*2].ans_max,tree[p*2+1].ans_max);
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].ans_max=0;
		if (l==r) {
			tree[p].ans_max=tree[p].ans_total=a[l];
			return;
		}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify_(int p,int MOD) {
		if (tree[p].l==tree[p].r) {
			tree[p].ans_max%=MOD;
			tree[p].ans_total%=MOD;
			return;
		}
		if (tree[p*2].ans_max>=MOD)modify_(p*2,MOD);
		if (tree[p*2+1].ans_max>=MOD)modify_(p*2+1,MOD);
		up(p);
	}
	void modify_mod(int p,int l,int r,int MOD) {
		if (l>r)return;
		if (l<=tree[p].l&&tree[p].r<=r) {
			modify_(p,MOD);
			return;
		}
		if (l<=tree[p*2].r) {modify_mod(p*2,l,r,MOD);}
		if (tree[p*2+1].l<=r) {modify_mod(p*2+1,l,r,MOD);}
		up(p);
	}
	void modify_one(int p,int x,int val) {
		if (tree[p].l==tree[p].r) {
			tree[p].ans_max=tree[p].ans_total=val;
			return;
		}
		if (x<=tree[p*2].r)modify_one(p*2,x,val);
		if (tree[p*2+1].l<=x)modify_one(p*2+1,x,val);
		up(p);
	}
	int query_total(int p,int l,int r) {
		if (l>r)return 0;
		if (l<=tree[p].l&&tree[p].r<=r) {return tree[p].ans_total;}
		int ans=0;
		if (l<=tree[p*2].r) {ans+=query_total(p*2,l,r);}
		if (tree[p*2+1].l<=r) {ans+=query_total(p*2+1,l,r);}
		return ans;
	}
}seg;
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++)cin>>a[i];
	seg.build(1,1,n);
	for (int i=1;i<=m;i++) {
		int op,l,r,k,x;
		cin>>op;
		if (op==1) {
			cin>>l>>r;
			cout<<seg.query_total(1,l,r)<<endl;
		}
		else if (op==2) {
			cin>>l>>r>>x;
			seg.modify_mod(1,l,r,x);
		}
		else {
			cin>>k>>x;
			seg.modify_one(1,k,x);
		}
	}
}
/*
0000000 0
0000001 1
0000010 2
0000011 3
0000100 4
0000111 5
0000110 6

0001000 7 0 5
0001111 8
0001110 9
0010000 10
0011111 11
0011110 12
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