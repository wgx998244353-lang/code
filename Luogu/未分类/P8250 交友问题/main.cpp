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
constexpr int N=1e6+5;
int n,m,dis[N],vis[N];
struct edge{int v,w;};
vector<edge>e[N];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v,w;
		cin>>u>>v>>w;
		e[u].push_back({v,w});
	}
	for (int i=1;i<=n;i++) {
		dis[i]=1e18;
		vis[i]=0;
	}
	priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<>>pq;
	priority_queue<pair<pii,pii>,vector<pair<pii,pii>>,greater<>>pq2;
	pq2.push({{0,0},{0,1}});
	while (!pq2.empty()) {
		int dt=0;
		pii p={-1e18,-1e18};
		while (!pq2.empty()) {
			pair<pii,pii>q=pq2.top();
			pq2.pop();
			int u=q.second.second,s=q.second.first;
			if (q.first!=p)dt++;
			p=q.first;
			pq.push({dt,{s,u}});
		}
		while (!pq.empty()) {
			pair<int,pii>q=pq.top();
			pq.pop();
			int u=q.second.second,s=q.second.first,rk=q.first;
			if (vis[u])continue;
			dis[u]=s;vis[u]=1;
			for (int i=0;i<(int)e[u].size();i++) {
				int v=e[u][i].v,w=e[u][i].w;
				if (vis[v])continue;
				pq2.push({{rk,w},{add(mul(dis[u],10),w),v}});
			}
		}
	}
	for (int i=2;i<=n;i++)cout<<dis[i]<<endl;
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