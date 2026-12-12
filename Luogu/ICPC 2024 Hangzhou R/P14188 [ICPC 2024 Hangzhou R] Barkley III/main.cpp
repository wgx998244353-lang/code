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
constexpr int N=1e6+5,Max=9223372036854775807ll;
int n,q,a[N];
struct node{int S,T,l,r,tag;};
struct segtree {
	node tree[N*4];
	node up(node l,node r) {
		node p={0,0,l.l,r.r,Max};
		p.S=l.S&r.S;
		p.T=(l.T&r.S)|(r.T&l.S);
		return p;
	}
	void add_(int p,int val) {
		tree[p].S&=val;
		if (tree[p].l==tree[p].r)tree[p].T=tree[p].S^Max;
		else tree[p].T&=val;
		tree[p].tag&=val;
	}
	void down(int p) {
		if (tree[p].tag==Max)return;
		add_(p*2,tree[p].tag);
		add_(p*2+1,tree[p].tag);
		tree[p].tag=Max;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].tag=Max;
		if (l==r) {
			tree[p].S=a[l];
			tree[p].T=a[l]^Max;
			return;
		}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		tree[p]=up(tree[p*2],tree[p*2+1]);
	}
	void modify(int p,int l,int r,int val) {
		if (l<=tree[p].l&&tree[p].r<=r) {
			add_(p,val);
			return;
		}
		down(p);
		if (l<=tree[p*2].r)modify(p*2,l,r,val);
		if (tree[p*2+1].l<=r)modify(p*2+1,l,r,val);
		tree[p]=up(tree[p*2],tree[p*2+1]);
	}
	void modify_(int p,int x,int val) {
		if (tree[p].l==tree[p].r) {
			tree[p].S=val;
			tree[p].T=val^Max;
			return;
		}
		down(p);
		if (x<=tree[p*2].r)modify_(p*2,x,val);
		else modify_(p*2+1,x,val);
		tree[p]=up(tree[p*2],tree[p*2+1]);
	}
	node query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p];
		down(p);
		if (l<=tree[p*2].r&&tree[p*2+1].l<=r)return up(query(p*2,l,r),query(p*2+1,l,r));
		else if (l<=tree[p*2].r)return query(p*2,l,r);
		return query(p*2+1,l,r);
	}
	int query_(int p,int l,int r,int id) {
		if (tree[p].S&(1ll<<id))return -1;
		if (tree[p].l==tree[p].r)return tree[p].S;
		down(p);
		if (l<=tree[p*2].r) {
			int ans=query_(p*2,l,r,id);
			if (ans!=-1)return ans;
		}
		if (tree[p*2+1].l<=r)return query_(p*2+1,l,r,id);
		return -1;
	}
}seg;
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<=n;i++)cin>>a[i];
	seg.build(1,1,n);
	for (int i=1;i<=q;i++) {
		int op,l,r,s,x;
		cin>>op;
		if (op==1) {
			cin>>l>>r>>x;
			seg.modify(1,l,r,x);
		}
		else if (op==2) {
			cin>>s>>x;
			seg.modify_(1,s,x);
		}
		else {
			cin>>l>>r;
			node ans=seg.query(1,l,r);
			if (ans.T==0)cout<<ans.S<<endl;
			else {
				int id=0;
				for (int j=62;j>=0;j--)
					if (ans.T&(1ll<<j)) {
						id=j;
						break;
					}
				cout<<(ans.S|(ans.T&(seg.query_(1,l,r,id)^Max)))<<endl;
			}
		}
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