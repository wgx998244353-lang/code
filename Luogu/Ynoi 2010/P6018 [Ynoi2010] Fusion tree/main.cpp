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
constexpr int N=5e5+5;
int n,q,a[N],b[N],fa[N];
vector<int>e[N];
struct Trie {
	int tree[N*35][2],tag[N*35],ans[N][35],rt[N],sum;
	void modify(int s,int x) {
		if (!rt[x])rt[x]=++sum;
		int p=rt[x];
		for (int i=0;i<30;i++) {
			int id=((s>>i)&1);
			if (!tree[p][id])tree[p][id]=++sum;
			p=tree[p][id];
			tag[p]^=1;
			ans[x][i]^=id;
		}
	}
	void modify_all(int p,int x,int id) {
		if (id==30)return;
		ans[x][id]^=tag[tree[p][0]]^tag[tree[p][1]];
		swap(tree[p][0],tree[p][1]);
		if (tree[p][0])modify_all(tree[p][0],x,id+1);
	}
	int query(int x) {
		int ans_=0;
		for (int i=0;i<30;i++)ans_+=(ans[x][i]<<i);
		return ans_;
	}
}trie;
void dfs(int u,int fa_) {
	fa[u]=fa_;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		trie.modify(a[v],u);
		dfs(v,u);
	}
}
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i=1;i<=n;i++)cin>>a[i];
	dfs(1,0);
	// cout<<trie.query(2)<<endl;
	for (int i=1;i<=q;i++) {
		int op,x,s;
		cin>>op>>x;
		if (op==1) {
			if (trie.rt[x])trie.modify_all(trie.rt[x],x,0);
			if (fa[fa[x]])trie.modify(a[fa[x]]+b[fa[fa[x]]],fa[fa[x]]);
			if (fa[x])a[fa[x]]++;
			if (fa[fa[x]])trie.modify(a[fa[x]]+b[fa[fa[x]]],fa[fa[x]]);
			b[x]++;
		}
		else if (op==2) {
			cin>>s;
			if (fa[x])trie.modify(a[x]+b[fa[x]],fa[x]);
			a[x]-=s;
			if (fa[x])trie.modify(a[x]+b[fa[x]],fa[x]);
		}
		else {
			if (trie.rt[x])cout<<(trie.query(x)^((fa[x]?a[fa[x]]:0)+(fa[fa[x]]?b[fa[fa[x]]]:0)))<<endl;
			else cout<<((fa[x]?a[fa[x]]:0)+(fa[fa[x]]?b[fa[fa[x]]]:0))<<endl;
		}
	}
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