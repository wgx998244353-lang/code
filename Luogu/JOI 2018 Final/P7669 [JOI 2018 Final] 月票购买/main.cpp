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
constexpr int N=1e5+5,M=2e5+5;
int n,m,dis1[N],dis2[N],dis3[N],dis4[N],S,T,U,V,vis[N],d_1[N],d_2[N],mn_d_1[N],mn_d_2[N];
struct node{int u,v,w;}eg[M];
struct edge{int v,w;};
vector<edge>e[N],f[N];
void dij(int x,int dis[]) {
	for (int i=1;i<=n;i++)dis[i]=1e18;
	for (int i=1;i<=n;i++)vis[i]=0;
	priority_queue<pii,vector<pii>,greater<>>pq;
	pq.push({0,x});
	dis[x]=0;
	while (!pq.empty()) {
		pii qp=pq.top();
		pq.pop();
		int u=qp.second,s=qp.first;
		if (vis[u])continue;
		vis[u]=1;
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i].v,w=e[u][i].w;
			if (dis[v]>s+w) {
				dis[v]=s+w;
				pq.push({s+w,v});
			}
		}
	}
}
inline void solve() {
	n=read();m=read();S=read();T=read();U=read();V=read();
	for (int i=1;i<=m;i++) {
		int u,v,w;
		u=read();v=read();w=read();
		e[u].push_back({v,w});
		e[v].push_back({u,w});
		eg[i]={u,v,w};
	}
	dij(S,dis1);
	dij(T,dis2);
	dij(U,dis3);
	dij(V,dis4);
	int mn=dis3[V];
	for (int i=1;i<=n;i++) {
		e[i].clear();
		f[i].clear();
	}
	for (int i=1;i<=m;i++) {
		int u=eg[i].u,v=eg[i].v,w=eg[i].w;
		if (dis1[u]+w+dis2[v]==dis1[T]) {
			e[u].push_back({v,w});
			d_1[v]++;
			f[v].push_back({u,w});
			d_2[u]++;
		}
		if (dis1[v]+w+dis2[u]==dis1[T]) {
			f[u].push_back({v,w});
			d_2[v]++;
			e[v].push_back({u,w});
			d_1[u]++;
		}
	}
	queue<int>q;
	q.push(S);
	for (int i=1;i<=n;i++)mn_d_1[i]=dis3[i];
	while (!q.empty()) {
		int u=q.front();
		q.pop();
		mn=min(mn,dis4[u]+mn_d_1[u]);
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i].v;
			d_1[v]--;
			mn_d_1[v]=min(mn_d_1[v],mn_d_1[u]);
			if (!d_1[v])q.push(v);
		}
	}
	q.push(T);
	for (int i=1;i<=n;i++)mn_d_2[i]=dis3[i];
	while (!q.empty()) {
		int u=q.front();
		q.pop();
		mn=min(mn,dis4[u]+mn_d_2[u]);
		for (int i=0;i<(int)f[u].size();i++) {
			int v=f[u][i].v;
			d_2[v]--;
			mn_d_2[v]=min(mn_d_2[v],mn_d_2[u]);
			if (!d_2[v])q.push(v);
		}
	}
	cout<<mn<<endl;
}
/*
hxf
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