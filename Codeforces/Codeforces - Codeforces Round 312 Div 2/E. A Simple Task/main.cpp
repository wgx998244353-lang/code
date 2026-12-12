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
	node tree[N*4];
	void add(int p,int s) {
		tree[p].ans=s*(tree[p].r-tree[p].l+1);
		tree[p].tag=s;
	}
	void down(int p) {
		if (tree[p].tag==-1) {return;}
		add(p*2,tree[p].tag);
		add(p*2+1,tree[p].tag);
		tree[p].tag=-1;
	}
	void up(int p) {
		tree[p].ans=tree[p*2].ans+tree[p*2+1].ans;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].ans=0;tree[p].tag=-1;
		if (l==r) {return;}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify(int p,int l,int r,int s) {
		if (l>r)return;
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
		if (l>r)return 0;
		if (l<=tree[p].l&&tree[p].r<=r) {return tree[p].ans;}
		down(p);
		int ans_=0;
		if (l<=tree[p*2].r) {ans_+=query(p*2,l,r);}
		if (tree[p*2+1].l<=r) {ans_+=query(p*2+1,l,r);}
		return ans_;
	}
}seg[26];
int n,m,d[26];
string s;
inline void solve() {
	cin>>n>>m>>s;
	s=" "+s;
	for (int i=0;i<26;i++)seg[i].build(1,1,n);
	for (int i=1;i<=n;i++)seg[s[i]-'a'].modify(1,i,i,1);
	for (int i=1;i<=m;i++) {
		int l,r,x;
		cin>>l>>r>>x;
		for (int j=0;j<26;j++) {
			d[j]=seg[j].query(1,l,r);
			seg[j].modify(1,l,r,0);
		}
		if (x==1) {
			int L=l;
			for (int j=0;j<26;j++) {
				seg[j].modify(1,L,L+d[j]-1,1);
				L+=d[j];
			}
		}
		else {
			int L=l;
			for (int j=25;j>=0;j--) {
				seg[j].modify(1,L,L+d[j]-1,1);
				L+=d[j];
			}
		}
	}
	for (int i=1;i<=n;i++)
		for (int j=0;j<26;j++)
			if (seg[j].query(1,i,i)) {
				cout<<char(j+'a');
				break;
			}
	cout<<endl;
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