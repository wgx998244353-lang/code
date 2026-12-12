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
int n,m,last[N];
unordered_map<int,int>Val;
struct node{int lt,rt,ans,sum;};
struct P_segtree{
	node tree[N*55];
	int cnt,root[N*2];
	void up(int p) {
		tree[p].ans=tree[tree[p].lt].ans+tree[tree[p].rt].ans;
		tree[p].sum=tree[tree[p].lt].sum+tree[tree[p].rt].sum;
	}
	void build(int &p,int l,int r) {
		if (!p)p=++cnt;
		if (l==r) {
			tree[p].ans=tree[p].sum=0;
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
			tree[now_p].sum+=Val[l]*val;
			tree[now_p].ans+=val;
			return;
		}
		int mid=(l+r)/2;
		if (pos<=mid)modify(tree[now_p].lt,tree[last_p].lt,l,mid,pos,val);
		else modify(tree[now_p].rt,tree[last_p].rt,mid+1,r,pos,val);
		up(now_p);
	}
	int query(int p,int l,int r,int sum) {
		if (l==r)return Val[l]*min(sum,tree[p].ans);
		int mid=(l+r)/2;
		if (sum<=tree[tree[p].lt].ans)return query(tree[p].lt,l,mid,sum);
		return tree[tree[p].lt].sum+query(tree[p].rt,mid+1,r,sum-tree[tree[p].lt].ans);
	}
}P_seg;
vector<pii>vt[N];
struct toge{int l,r,val;}toge[N];
struct discrete{int s,id;}disc[N];
bool cmp(discrete at,discrete bt){return at.s<bt.s;}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {
		cin>>toge[i].l>>toge[i].r>>toge[i].val;
		disc[i]={toge[i].val,i};
	}
	sort(disc+1,disc+n+1,cmp);
	toge[disc[1].id].val=1;
	for (int i=2;i<=n;i++) {
		toge[disc[i].id].val=toge[disc[i-1].id].val;
		if (disc[i].s!=disc[i-1].s)toge[disc[i].id].val++;
	}
	for (int i=1;i<=n;i++)Val[toge[disc[i].id].val]=disc[i].s;
	for (int i=1;i<=n;i++) {
		int l=toge[i].l,r=toge[i].r,val=toge[i].val;
		vt[l].push_back({val,1});
		vt[r+1].push_back({val,-1});
	}
	P_seg.build(P_seg.root[0],1,n);
	int t1=0;
	for (int i=1;i<=m;i++) {
		for (int j=0;j<(int)vt[i].size();j++) {
			int id=vt[i][j].first,val=vt[i][j].second;
			t1++;
			P_seg.modify(P_seg.root[t1],P_seg.root[t1-1],1,n,id,val);
		}
		last[i]=t1;
	}
	int pre=1;
	for (int i=1;i<=m;i++) {
		int x,a,b,c,k;
		cin>>x>>a>>b>>c;
		k=1+(a*pre+b)%c;
		pre=P_seg.query(P_seg.root[last[x]],1,n,k);
		cout<<pre<<endl;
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