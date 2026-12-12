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
int n,m,dis[N],vis[N];
struct edge{int v,w;};
vector<edge>e[N];
void bfs() {
	for (int i=0;i<=n;i++)dis[i]=-1e18;
	deque<int>dq;
	dq.push_back(0);
	dis[0]=0;vis[0]=1;
	while (!dq.empty()) {
		int u=dq.front();
		dq.pop_front();
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i].v,w=e[u][i].w;
			if (vis[v])continue;
			dis[v]=dis[u]+w;vis[v]=1;
			if (!w)dq.push_front(v);
			else dq.push_back(v);
		}
	}
}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int l,r;
		cin>>l>>r;
		e[l-1].push_back({r,0});
		e[r].push_back({l-1,0});
	}
	for (int i=0;i<=n;i++) {
		e[i].push_back({i+1,1});
		e[i+1].push_back({i,1});
	}
	bfs();
	for (int i=1;i<=n;i++)
		if (dis[i-1]>dis[i])cout<<1;
		else cout<<0;
	cout<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}