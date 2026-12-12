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
int n,m,dis[N][4],vis[N][4];
struct edge{int v,w;};
vector<edge>e[N];
void dij() {
	for (int i=1;i<=n;i++)
		for (int j=0;j<4;j++) {
			vis[i][j]=0;
			dis[i][j]=1e18;
		}
	priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<>>pq;
	pq.push({0,{1,0}});
	dis[1][0]=0;
	while (!pq.empty()) {
		pair<int,pii>qp=pq.top();
		pq.pop();
		int u=qp.second.first,id=qp.second.second,s=qp.first;
		if (vis[u][id])continue;
		vis[u][id]=1;
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i].v,w=e[u][i].w;
			if (id==0) {
				if (dis[v][0]>s+w) {
					dis[v][0]=s+w;
					pq.push({s+w,{v,0}});
				}
				if (dis[v][1]>s) {
					dis[v][1]=s;
					pq.push({s,{v,1}});
				}
				if (dis[v][2]>s+w*2) {
					dis[v][2]=s+w*2;
					pq.push({s+w*2,{v,2}});
				}
				if (dis[v][3]>s+w) {
					dis[v][3]=s+w;
					pq.push({s+w,{v,3}});
				}
			}
			if (id==1) {
				if (dis[v][1]>s+w) {
					dis[v][1]=s+w;
					pq.push({s+w,{v,1}});
				}
				if (dis[v][3]>s+w*2) {
					dis[v][3]=s+w*2;
					pq.push({s+w*2,{v,3}});
				}
			}
			if (id==2) {
				if (dis[v][2]>s+w) {
					dis[v][2]=s+w;
					pq.push({s+w,{v,2}});
				}
				if (dis[v][3]>s) {
					dis[v][3]=s;
					pq.push({s,{v,3}});
				}
			}
			if (id==3) {
				if (dis[v][3]>s+w) {
					dis[v][3]=s+w;
					pq.push({s+w,{v,3}});
				}
			}
		}
	}
}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v,w;
		cin>>u>>v>>w;
		e[u].push_back({v,w});
		e[v].push_back({u,w});
	}
	dij();
	for (int i=2;i<=n;i++)cout<<dis[i][3]<<" ";
	cout<<endl;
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