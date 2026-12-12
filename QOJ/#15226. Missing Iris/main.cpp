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
constexpr int N=5e5+5;
int n,k,col[N],dis1[N],dis2[N],dep[N];
int Fa[N][21],ans_1[N][21],ans_2[N][21];
struct node{int lca,ans1,ans2;};
vector<int>e[N];
void Fi_dfs(int u,int fa) {
	dis1[u]=dis2[u]=(int)1e18;
	if (col[u])dis1[u]=0;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		Fi_dfs(v,u);
		if (dis1[v]+1<dis1[u]) {
			dis2[u]=dis1[u];
			dis1[u]=dis1[v]+1;
		}
		else if (dis1[v]+1<dis2[u])
			dis2[u]=dis1[v]+1;
	}
}
void Se_dfs(int u,int fa) {
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		if (dis1[u]!=dis1[v]+1) {
			if (dis1[u]+1<dis1[v]) {
				dis2[v]=dis1[v];
				dis1[v]=dis1[u]+1;
			}
			else if (dis1[u]+1<dis2[v])
				dis2[v]=dis1[u]+1;
		}
		else {
			if (dis2[u]+1<dis1[v]) {
				dis2[v]=dis1[v];
				dis1[v]=dis2[u]+1;
			}
			else if (dis2[u]+1<dis2[v])
				dis2[v]=dis2[u]+1;
		}
		Se_dfs(v,u);
	}
}
void dfs(int u,int fa) {
	dep[u]=dep[fa]+1;
	Fa[u][0]=fa;
	ans_1[u][0]=3*dis1[u]-dep[u];
	ans_2[u][0]=3*dis1[u]+dep[u];
	for (int i=1;i<=20;i++) {
		Fa[u][i]=Fa[Fa[u][i-1]][i-1];
		ans_1[u][i]=min(ans_1[u][i-1],ans_1[Fa[u][i-1]][i-1]);
		ans_2[u][i]=min(ans_2[u][i-1],ans_2[Fa[u][i-1]][i-1]);
	}
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		dfs(v,u);
	}
}
node LCA(int u,int v) {
	int ans1=1e18,ans2=1e18;
	if (dep[u]>dep[v]) {
		for (int i=20;i>=0;i--)
			if (dep[Fa[u][i]]>=dep[v]) {
				ans1=min(ans1,ans_1[u][i]);
				u=Fa[u][i];
			}
	}
	else if (dep[v]>dep[u]) {
		for (int i=20;i>=0;i--)
			if (dep[Fa[v][i]]>=dep[u]) {
				ans2=min(ans2,ans_2[v][i]);
				v=Fa[v][i];
			}
	}
	if (u==v)return {u,min(ans1,ans_1[u][0]),min(ans2,ans_2[v][0])};
	for (int i=20;i>=0;i--)
		if (Fa[u][i]!=Fa[v][i]) {
			ans1=min(ans1,ans_1[u][i]);
			ans2=min(ans2,ans_2[v][i]);
			u=Fa[u][i];
			v=Fa[v][i];
		}
	return {Fa[u][0],min(ans1,ans_1[u][1]),min(ans2,ans_2[v][1])};
}
int query(int u,int v) {
	node ans=LCA(u,v);
	int lca=ans.lca,ans1=ans.ans1,ans2=ans.ans2;
	int dis_u_v=dep[u]+dep[v]-2*dep[lca];
	return min(dis_u_v*2,min(dis_u_v+dep[u]+ans1,2*dis_u_v-dep[v]+ans2));
}
/*
i+3*d[v]+dis(x,y)
dis(x,y)+3*d[v]+(dep[x]-dep[v])=dis(x,y)+dep[x]+(3*d[v]-dep[v])
dis(x,y)+3*d[v]+(dis(x,y)-(dep[y]-dep[v]))=2*dis(x,y)-dep[y]+(3*d[v]+dep[v])
*/
inline void solve() {
	cin>>n>>k;
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i=1;i<=k;i++) {
		int x;
		cin>>x;
		col[x]=1;
	}
	Fi_dfs(1,0);
	Se_dfs(1,0);
	dfs(1,0);
	int q;
	cin>>q;
	for (int i=1;i<=q;i++) {
		int x,y;
		cin>>x>>y;
		cout<<query(x,y)<<endl;
	}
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