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
int n,len,k,a[N],b[N*4],ans;
struct edge{int l,r;}e[N];
bool cmp(edge e,edge f){return e.l<f.l;}
struct node{int l,r,ans,tag;};
struct segtree {
	node tree[N*4];
	void up(int p) {
		tree[p].ans=max(tree[p*2].ans,tree[p*2+1].ans);
	}
	void add(int p,int s) {
		tree[p].ans+=s;
		tree[p].tag+=s;
	}
	void down(int p) {
		if (!tree[p].tag)return;
		add(p*2,tree[p].tag);
		add(p*2+1,tree[p].tag);
		tree[p].tag=0;
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].tag=tree[p].ans=0;
		if (l==r) {
			tree[p].ans=a[l];
			return;
		}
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
		if (l<=tree[p*2].r)modify(p*2,l,r,s);
		if (tree[p*2+1].l<=r)modify(p*2+1,l,r,s);
		up(p);
	}
	int query(int p,int l,int r) {
		if (l>r)return 0;
		if (l<=tree[p].l&&tree[p].r<=r)return tree[p].ans;
		down(p);
		int ans=-1e18;
		if (l<=tree[p*2].r)ans=max(ans,tree[p*2].ans);
		if (tree[p*2+1].l<=r)ans=max(ans,tree[p*2+1].ans);
		return ans;
	}
}seg;
inline void solve() {
	for (int i=0;i<=n*4;i++)b[i]=0;
	ans=0;
	cin>>n>>len>>k;
	for (int i=1;i<=n;i++) {
		int l,r;
		cin>>l;
		r=l+len-1;
		b[l]++;
		b[r+1]--;
		e[i]={l,r};
	}
	int mx=0;
	for (int i=0;i<=n*4;i++) {
		if (i!=0)b[i]+=b[i-1];
		if (b[i]==k)mx++;
	}
	// for (int i=0;i<=n*4;i++)cout<<b[i]<<" ";
	// cout<<endl;
	for (int i=0;i<=len-1;i++)b[i]++;
	int d=0,s=0;
	for (int i=0;i<=n*4;i++)
		if (b[i]==k)ans++;
	for (int i=0;i<=len-1;i++) {
		if (b[i]==k)s--;
		if (b[i]==k+1)s++;
	}
	sort(e+1,e+n+1,cmp);
	// cout<<s<<endl;
	// for (int i=0;i<=n*4;i++)cout<<b[i]<<" ";
	// cout<<endl;
	for (int i=1;i<=n;i++) {
		while (d<e[i].l) {
			if (b[d]==k)s++;
			if (b[d]==k+1)s--;
			if (b[d+len]==k)s--;
			if (b[d+len]==k+1)s++;
			d++;
		}
		a[i]=s;
		// cout<<e[i].l<<" "<<e[i].r<<" "<<s<<endl;
	}
	seg.build(1,1,n);
	// cout<<seg.query(1,1,n)<<endl;
	// cout<<ans<<endl;
	// for (int i=0;i<=n*4;i++)cout<<b[i]<<" ";
	// cout<<endl;
	mx=max(mx,ans+seg.query(1,1,n));
	for (int i=0;i+len<=n*4;i++) {
		if (b[i]==k+2) {
			int l=1,r=n;
			while (l<r) {
				int mid=(l+r)/2;
				if (i>e[mid].r)l=mid+1;
				else r=mid;
			}
			int L=l,R=n;
			while (L<=R) {
				int mid=(L+R)/2;
				if (i>=e[mid].l)L=mid+1;
				else R=mid-1;
			}
			// cout<<"er:"<<endl;
			// cout<<i<<endl;
			// cout<<l<<" "<<R<<endl;
			// cout<<endl;
			seg.modify(1,l,R,1);
		}
		if (b[i]==k+1) {
			int l=1,r=n;
			while (l<r) {
				int mid=(l+r)/2;
				if (i>e[mid].r)l=mid+1;
				else r=mid;
			}
			int L=1,R=n;
			while (L<=R) {
				int mid=(L+R)/2;
				if (i>=e[mid].l)L=mid+1;
				else R=mid-1;
			}
			// cout<<"er:"<<endl;
			// cout<<i<<endl;
			// cout<<l<<" "<<R<<endl;
			// cout<<endl;
			seg.modify(1,l,R,-2);
			ans++;
		}
		if (b[i]==k) {
			int l=1,r=n;
			while (l<r) {
				int mid=(l+r)/2;
				if (i>e[mid].r)l=mid+1;
				else r=mid;
			}
			int L=l,R=n;
			while (L<=R) {
				int mid=(L+R)/2;
				if (i>=e[mid].l)L=mid+1;
				else R=mid-1;
			}
			// cout<<"er:"<<endl;
			// cout<<i<<endl;
			// cout<<l<<" "<<R<<endl;
			// cout<<endl;
			seg.modify(1,l,R,1);
			ans--;
		}
		b[i]--;
		int q=i+len;
		if (b[q]==k+1) {
			int l=1,r=n;
			while (l<r) {
				int mid=(l+r)/2;
				if (q>e[mid].r)l=mid+1;
				else r=mid;
			}
			int L=l,R=n;
			while (L<=R) {
				int mid=(L+R)/2;
				if (q>=e[mid].l)L=mid+1;
				else R=mid-1;
			}
			// cout<<"er:"<<endl;
			// cout<<q<<endl;
			// cout<<l<<" "<<R<<endl;
			// cout<<endl;
			seg.modify(1,l,R,-1);
		}
		if (b[q]==k) {
			int l=1,r=n;
			while (l<r) {
				int mid=(l+r)/2;
				if (q>e[mid].r)l=mid+1;
				else r=mid;
			}
			int L=l,R=n;
			while (L<=R) {
				int mid=(L+R)/2;
				if (q>=e[mid].l)L=mid+1;
				else R=mid-1;
			}
			// cout<<"er:"<<endl;
			// cout<<q<<endl;
			// cout<<l<<" "<<R<<endl;
			// cout<<endl;
			seg.modify(1,l,R,2);
			ans--;
		}
		if (b[q]==k-1) {
			int l=1,r=n;
			while (l<r) {
				int mid=(l+r)/2;
				if (q>e[mid].r)l=mid+1;
				else r=mid;
			}
			int L=l,R=n;
			while (L<=R) {
				int mid=(L+R)/2;
				if (q>=e[mid].l)L=mid+1;
				else R=mid-1;
			}
			// cout<<"er:"<<endl;
			// cout<<q<<endl;
			// cout<<l<<" "<<R<<endl;
			// cout<<endl;
			seg.modify(1,l,R,-1);
			ans++;
		}
		b[q]++;
		// cout<<seg.query(1,1,n)<<endl;
		// cout<<ans<<endl;
		// for (int i=0;i<=n*4;i++)cout<<b[i]<<" ";
		// cout<<endl;
		mx=max(mx,ans+seg.query(1,1,n));
	}
	cout<<mx<<endl;
}
/*
1 1 2 1 1 0 1 1 1 0 0 0 0
1 1 2 1 1 1 2 2 1 0 0 0 0
1 1 2 1 1 0 2 2 2 0 0 0 0
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}