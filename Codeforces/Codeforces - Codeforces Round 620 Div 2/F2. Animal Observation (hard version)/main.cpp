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
constexpr int N=50+5,M=2e4+5;
int n,m,k,val_[N][M],dp[M];
struct node{int l,r,ans,tag;};
struct segtree {
	node tree[M*4];
	void up(int p) {
		tree[p].ans=max(tree[p*2].ans,tree[p*2+1].ans);
	}
	void update(int p,int val) {
		tree[p].ans+=val;
		tree[p].tag+=val;
	}
	void down(int p) {
		if (!tree[p].tag)return;
		update(p*2,tree[p].tag);
		update(p*2+1,tree[p].tag);
		tree[p].tag=0;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].tag=0;
		if (l==r) {
			tree[p].ans=dp[l];
			return;
		}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify(int p,int l,int r,int val) {
		if (l<=tree[p].l&&tree[p].r<=r) {
			update(p,val);
			return;
		}
		down(p);
		if (l<=tree[p*2].r) {modify(p*2,l,r,val);}
		if (tree[p*2+1].l<=r) {modify(p*2+1,l,r,val);}
		up(p);
	}
	int query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r) {return tree[p].ans;}
		down(p);
		int ans=0;
		if (l<=tree[p*2].r) {ans=max(ans,query(p*2,l,r));}
		if (tree[p*2+1].l<=r) {ans=max(ans,query(p*2+1,l,r));}
		return ans;
	}
}seg;
void red_val(int x,int y) {
	int l=max(1ll,x-k+1),r=min(m-k+1,x),w=val_[y][x]-val_[y][x-1];
	seg.modify(1,l,r,-w);
	// cout<<l<<" "<<r<<endl;
	// cout<<m-k+1<<" "<<x<<" "<<x-k+1<<endl;
}
void add_val(int x,int y) {
	int l=max(1ll,x-k+1),r=min(m-k+1,x),w=val_[y][x]-val_[y][x-1];
	seg.modify(1,l,r,w);
}
inline void solve() {
	cin>>n>>m>>k;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++) {
			cin>>val_[i][j];
			val_[i][j]+=val_[i][j-1];
		}
	for (int i=1;i<=m-k+1;i++) {
		int l=i,r=l+k-1;
		int w=val_[1][r]-val_[1][l-1]+val_[2][r]-val_[2][l-1];
		dp[i]=w;
	}
	for (int i=3;i<=n+1;i++) {
		seg.build(1,1,m-k+1);
		// for (int j=1;j<=m-k+1;j++)cout<<seg.query(1,j,j)<<" ";
		// cout<<endl;
		for (int j=1;j<k;j++)red_val(j,i-1);
		int l=1,r=k;
		while (r<=m) {
			red_val(r,i-1);
			int w=val_[i][r]-val_[i][l-1]+val_[i-1][r]-val_[i-1][l-1];
			// cout<<l<<" "<<w<<endl;
			// for (int j=1;j<=m-k+1;j++)cout<<seg.query(1,j,j)<<" ";
			// cout<<endl;
			dp[l]=seg.query(1,1,m-k+1)+w;
			add_val(l,i-1);
			l++;r++;
		}
		// for (int j=1;j<=m-k+1;j++)cout<<dp[j]<<" ";
		// cout<<endl;
	}
	int mx=-1e18;
	for (int i=1;i<=m-k+1;i++)mx=max(mx,dp[i]);
	cout<<mx<<endl;
}
/*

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