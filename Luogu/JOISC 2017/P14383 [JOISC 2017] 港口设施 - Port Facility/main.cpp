#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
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
constexpr int N=1e6+5;
int n,at[N],bt[N],q[N*2],id[N*2],col[N];
struct node{int ans,id,tag,l,r;};
struct segtree {
	node tree[N*8];
	void up(int p) {
		if (tree[p*2].ans<tree[p*2+1].ans) {
			tree[p].ans=tree[p*2].ans;
			tree[p].id=tree[p*2].id;
		}
		else {
			tree[p].ans=tree[p*2+1].ans;
			tree[p].id=tree[p*2+1].id;
		}
	}
	void build(int p,int l,int r) {
		tree[p].l=l;tree[p].r=r;
		tree[p].ans=tree[p].tag=1e18;
		if (l==r) {return;}
		int mid=(l+r)/2;
		build(p*2,l,mid);
		build(p*2+1,mid+1,r);
		up(p);
	}
	void modify(int p,int x,int val,int id) {
		if (tree[p].l==tree[p].r) {
			tree[p].ans=val;
			tree[p].id=id;
			return;
		}
		if (x<=tree[p*2].r)modify(p*2,x,val,id);
		else modify(p*2+1,x,val,id);
		up(p);
	}
	pii query(int p,int l,int r) {
		if (l<=tree[p].l&&tree[p].r<=r)return {tree[p].ans,tree[p].id};
		pii ans={(int)1e18,0ll};
		if (l<=tree[p*2].r) {
			pii dt=query(p*2,l,r);
			if (ans.first>dt.first)ans=dt;
		}
		if (tree[p*2+1].l<=r) {
			pii dt=query(p*2+1,l,r);
			if (ans.first>dt.first)ans=dt;
		}
		return ans;
	}
}seg;
vector<int>e[N];
void dfs(int u,int fa) {
	col[u]=col[fa]^1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (col[v]!=-1)continue;
		dfs(v,u);
	}
}
stack<int>sk[2];
struct edge{int op,id;}et[N*2];
struct ed{int a,b,id;}qt[N];
bool cmp(ed e,ed f){return e.b<f.b;}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)col[i]=-1;
	for (int i=1;i<=n;i++) {
		int a,b;
		cin>>a>>b;
		et[a]={0,i};
		et[b]={1,i};
		qt[i]={a,b,i};
		at[i]=a;bt[i]=b;
	}
	seg.build(1,1,n*2);
	sort(qt+1,qt+n+1,cmp);
	for (int i=1;i<=n;i++) {
		int id_=0;
		while (1){
			pii ans=seg.query(1,qt[i].a,qt[i].b);
			if (ans.first>=qt[i].a)break;
			e[qt[i].id].push_back(ans.second);
			e[ans.second].push_back(qt[i].id);
			seg.modify(1,bt[ans.second],1e18,0);
			// cout<<i<<" "<<ans.second<<endl;
			if (!id_)id_=ans.second;
		}
		if (id_)seg.modify(1,bt[id_],at[id_],id_);
		seg.modify(1,qt[i].b,qt[i].a,qt[i].id);
	}
	col[0]=0;
	int ans=0;
	for (int i=1;i<=n;i++)
		if (col[i]==-1) {
			ans++;
			dfs(i,0);
		}
	// for (int i=1;i<=n;i++)cout<<col[i]<<' ';
	// cout<<endl;
	for (int i=1;i<=n*2;i++) {
		int op=et[i].op,id=et[i].id;
		if (!op)sk[col[id]].push(id);
		else {
			if (sk[col[id]].empty()||sk[col[id]].top()!=id) {
				cout<<0<<endl;
				return;
			}
			sk[col[id]].pop();
		}
	}
	cout<<qpow(2,ans)<<endl;
}
/*
1 2 1 0 1 2 1 2 1 0
1 2 1 0 -1 0 -1 0 -1 -2
1 2 3 2 1 2 1 2 1 0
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