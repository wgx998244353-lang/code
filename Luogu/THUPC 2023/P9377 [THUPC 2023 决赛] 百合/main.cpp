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
constexpr int N=(1ll<<17)+5,M=3e5+5,K=25;
int k,m,s,a[K],dis[N],vis[N];
bool vq[N][K][K];
struct edge{int v,w;};
vector<edge>e[N];
void dij(int x) {
	priority_queue<pii,vector<pii>,greater<>> pq;
	pq.push({0,x});
	memset(dis,0x3f,sizeof(dis));
	dis[x]=0;
	while (!pq.empty()) {
		pii qp=pq.top();
		pq.pop();
		int u=qp.second,s=qp.first;
		if (vis[u])continue;
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i].v,w=e[u][i].w;
			if (dis[v]>s+w) {
				dis[v]=s+w;
				pq.push({s+w,v});
			}
		}
		queue<pair<int,pii>>qt;
		qt.push({u,{0,0}});
		vq[u][0][0]=1;
		while (!qt.empty()) {
			pair<int,pii>pt=qt.front();
			qt.pop();
			int ut=pt.first,it_=pt.second.first,jt_=pt.second.second;
			if (it_==k&&dis[ut]>s+a[jt_]) {
				dis[ut]=s+a[jt_];
				pq.push({s+a[jt_],ut});
			}
			if (it_+1<=k&&!vq[ut][it_+1][jt_]) {
				vq[ut][it_+1][jt_]=true;
				qt.push({ut,{it_+1,jt_}});
			}
			if (it_+1<=k&&!vq[ut^(1ll<<it_)][it_+1][jt_+1]) {
				vq[ut^(1ll<<it_)][it_+1][jt_+1]=true;
				qt.push({ut^(1ll<<it_),{it_+1,jt_+1}});
			}
		}
	}
}
inline void solve() {
	cin>>k>>m>>s;
	for (int i=1;i<=k;i++)cin>>a[i];
	for (int i=1;i<=m;i++) {
		int u,v,w;
		cin>>u>>v>>w;
		e[u].push_back({v,w});
		e[v].push_back({u,w});
	}
	dij(s);
	for (int i=0;i<(1ll<<k);i++)cout<<dis[i]<<" ";
	cout<<endl;
}
/*
(a,i,j)->(a,i + 1, j)边权0，(a,i, j)->(a xor (2^i), i + 1, j + 1)边权0
(a,i,j)->(a,0,0)边权a[j]
(x,0,0)->(y,0,0)边权c[i]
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