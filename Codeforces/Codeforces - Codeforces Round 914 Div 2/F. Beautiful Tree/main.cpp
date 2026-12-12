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
constexpr int N=2e5+5,M=2.5e5+5;
int n,m,d[N],num,fa[N][20],num_1[N][20],num_2[N][20],rd[N*38],ans[N];
struct Edge{int to,next;};
Edge e[N*2];
int head_e[N*2],cnt_e;
void init_e() {
	memset(head_e,-1,sizeof(head_e));
	cnt_e=0;
}
void add_edge_e(int u,int v) {
	e[cnt_e].to=v;
	e[cnt_e].next=head_e[u];
	head_e[u]=cnt_e++;
}
Edge f[N*130];
int head_f[N*38],cnt_f;
void init_f() {
	memset(head_f,-1,sizeof(head_f));
	cnt_f=0;
}
void add_edge_f(int u,int v) {
	f[cnt_f].to=v;
	f[cnt_f].next=head_f[u];
	head_f[u]=cnt_f++;
	rd[v]++;
}
void dfs(int u,int fa_) {
	d[u]=d[fa_]+1;
	fa[u][0]=fa_;
	num_1[u][0]=num_2[u][0]=fa_;
	for (int i=1;i<=17;i++) {
		fa[u][i]=fa[fa[u][i-1]][i-1];
		if (!fa[u][i])continue;
		num_1[u][i]=++num;
		num_2[u][i]=++num;
		add_edge_f(num_1[u][i],num_1[u][i-1]);
		add_edge_f(num_1[u][i],num_1[fa[u][i-1]][i-1]);
		add_edge_f(num_2[u][i-1],num_2[u][i]);
		add_edge_f(num_2[fa[u][i-1]][i-1],num_2[u][i]);
	}
	for (int i=head_e[u];i!=-1;i=e[i].next) {
		int v=e[i].to;
		if (v==fa_)continue;
		dfs(v,u);
	}
}
int lca(int u,int v) {
	if (d[u]<d[v])swap(u,v);
	for (int i=17;i>=0;i--)
		if (d[fa[u][i]]>=d[v])u=fa[u][i];
	if (u==v)return u;
	for (int i=17;i>=0;i--)
		if (fa[u][i]!=fa[v][i]) {
			u=fa[u][i];
			v=fa[v][i];
		}
	return fa[u][0];
}
void connect_1(int u,int v,int c) {
	if (d[u]>d[v])add_edge_f(c,u);
	for (int i=17;i>=0;i--)
		if (d[fa[u][i]]>d[v]) {
			add_edge_f(c,num_1[u][i]);
			u=fa[u][i];
		}
}
void connect_2(int u,int v,int c) {
	if (d[u]>d[v])add_edge_f(u,c);
	for (int i=17;i>=0;i--)
		if (d[fa[u][i]]>d[v]) {
			add_edge_f(num_2[u][i],c);
			u=fa[u][i];
		}
}
void work1(int u,int v,int c) {
	int LCA=lca(u,v);
	if (LCA==c) {
		connect_1(u,c,c);
		connect_1(v,c,c);
		return;
	}
	if (lca(u,c)==c) {
		connect_1(u,c,c);
		connect_1(fa[c][0],LCA,c);
		connect_1(v,fa[LCA][0],c);
	}
	else {
		connect_1(u,fa[LCA][0],c);
		connect_1(v,c,c);
		connect_1(fa[c][0],LCA,c);
	}
}
void work2(int u,int v,int c) {
	int LCA=lca(u,v);
	if (LCA==c) {
		connect_2(u,c,c);
		connect_2(v,c,c);
		return;
	}
	if (lca(u,c)==c) {
		connect_2(u,c,c);
		connect_2(fa[c][0],LCA,c);
		connect_2(v,fa[LCA][0],c);
	}
	else {
		connect_2(u,fa[LCA][0],c);
		connect_2(v,c,c);
		connect_2(fa[c][0],LCA,c);
	}
}
inline void solve() {
	cin>>n>>m;
	init_e();init_f();
	num=n;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		add_edge_e(u,v);
		add_edge_e(v,u);
	}
	dfs(1,0);
	for (int i=1;i<=m;i++) {
		int op,u,v,c;
		cin>>op>>u>>v>>c;
		if (op==1)work1(u,v,c);
		else work2(u,v,c);
	}
	queue<int>q;
	for (int i=1;i<=num;i++)
		if (!rd[i])q.push(i);
	int qt=0,cnt=0;
	while (!q.empty()) {
		int u=q.front();
		q.pop();
		cnt++;
		if (u<=n)ans[u]=++qt;
		for (int i=head_f[u];i!=-1;i=f[i].next) {
			int v=f[i].to;
			rd[v]--;
			if (!rd[v])q.push(v);
		}
	}
	if (cnt!=num) {
		cout<<-1<<endl;
		return;
	}
	for (int i=1;i<=n;i++)cout<<ans[i]<<" ";
	cout<<endl;
}
/*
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