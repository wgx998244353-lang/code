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
int n,m,val[N],Val[N];
struct discrete{int s,id;}disc[N];
bool cmp(discrete at,discrete bt) {return at.s<bt.s;}
struct node{int id,lt,rt,sum,lt_max,rt_max;};
struct P_segtree{
	node tree[N*55];
	int cnt,root[N*2];
	node merge(int id,node lt,node rt) {
		node p={};
		p.id=id;p.lt=lt.id;p.rt=rt.id;
		p.sum=lt.sum+rt.sum;
		p.lt_max=max(lt.lt_max,lt.sum+rt.lt_max);
		p.rt_max=max(rt.rt_max,rt.sum+lt.rt_max);
		return p;
	}
	void up(int p) {
		tree[p]=merge(p,tree[tree[p].lt],tree[tree[p].rt]);
	}
	void build(int &p,int l,int r) {
		if (!p)p=++cnt;
		tree[p].id=p;
		if (l==r) {
			tree[p].sum=-1;
			tree[p].lt_max=tree[p].rt_max=0;
			return;
		}
		int mid=(l+r)/2;
		build(tree[p].lt,l,mid);
		build(tree[p].rt,mid+1,r);
		up(p);
	}
	void modify(int &now_p,int last_p,int l,int r,int pos) {
		now_p=++cnt;
		tree[now_p]=tree[last_p];
		tree[now_p].id=now_p;
		if (l==r) {
			tree[now_p].sum=tree[now_p].lt_max=tree[now_p].rt_max=1;
			return;
		}
		int mid=(l+r)/2;
		if (pos<=mid)modify(tree[now_p].lt,tree[last_p].lt,l,mid,pos);
		else modify(tree[now_p].rt,tree[last_p].rt,mid+1,r,pos);
		up(now_p);
	}
	node query(int p,int l,int r,int L,int R) {
		if (L>R)return {0,0,0,0,0,0};
		if (L<=l&&r<=R)return tree[p];
		int mid=(l+r)/2;
		if (L<=mid&&mid+1<=R)return merge(p,query(tree[p].lt,l,mid,L,R),query(tree[p].rt,mid+1,r,L,R));
		if (L<=mid)return query(tree[p].lt,l,mid,L,R);
		return query(tree[p].rt,mid+1,r,L,R);
	}
}P_seg;
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>disc[i].s;
		disc[i].id=i;
	}
	sort(disc+1,disc+n+1,cmp);
	val[disc[1].id]=1;
	for (int i=2;i<=n;i++) {
		val[disc[i].id]=val[disc[i-1].id];
		if (disc[i].s!=disc[i-1].s)val[disc[i].id]++;
	}
	for (int i=1;i<=n;i++)Val[val[disc[i].id]]=disc[i].s;
	int maxn=val[disc[n].id];
	P_seg.build(P_seg.root[maxn+1],1,n);
	for (int t=maxn;t>=1;t--) {
		P_seg.root[t]=P_seg.root[t+1];
		for (int i=1;i<=n;i++)
			if (val[i]==t)
				P_seg.modify(P_seg.root[t],P_seg.root[t],1,n,i);
	}
	cin>>m;
	int last=0;
	for (int i=1;i<=m;i++) {
		int a,b,c,d;
		cin>>a>>b>>c>>d;
		a=(a+last)%n;b=(b+last)%n;c=(c+last)%n;d=(d+last)%n;
		int q[4]={a,b,c,d};
		sort(q,q+4);
		a=q[0]+1;b=q[1]+1;c=q[2]+1;d=q[3]+1;
		int l=1,r=maxn,ans=1;
		while (l<=r) {
			int mid=(l+r)/2;
			int sum=P_seg.query(P_seg.root[mid],1,n,a,b-1).rt_max+P_seg.query(P_seg.root[mid],1,n,b,c).sum+P_seg.query(P_seg.root[mid],1,n,c+1,d).lt_max;
			if (sum>=0)ans=mid,l=mid+1;
			else r=mid-1;
		}
		last=Val[ans];
		cout<<Val[ans]<<endl;
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}