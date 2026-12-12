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
int n,m,d[N],vis[N],q[N],vq[N],mx,dt[N],t1,b[N];
stack<int>sk;
struct edge{int u,v;}eg[N];
vector<int>e[N];
void dfs(int u,int fa) {
	vis[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa)continue;
		if (!q[u]) {
			q[u]=v;
			q[v]=u;
		}
		dfs(v,u);
	}
}
void DFS(int u,int fa,int t) {
	if (t>t1) {
		t1=t;
		for (int i=1;i<=t1;i++)dt[i]=b[i];
	}
	b[t]=u;
	vq[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (!vq[q[u]]&&q[u]!=v)continue;
		DFS(v,u,t+1);
	}
	vq[u]=0;
}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
		d[u]++;d[v]++;
	}
	int f1=1;
	for (int i=1;i<=2*n;i++)
		if (d[i]>2) {
			f1=0;
			break;
		}
	if (f1) {
		int mx=0;
		for (int i=1;i<=2*n;i++)
			if (!vis[i]&&d[i]==1) {
				int u=i,h=0;
				while (1) {
					h++;
					vis[u]=1;
					int qt=u;
					for (int j=0;j<(int)e[u].size();j++) {
						int v=e[u][j];
						if (vis[v])continue;
						u=v;
						break;
					}
					if (qt==u)break;
				}
				mx=max(mx,h);
			}
		cout<<mx<<endl;
		for (int i=1;i<=2*n;i++)vis[i]=0;
		for (int i=1;i<=2*n;i++)
			if (!vis[i]&&d[i]==1) {
				int u=i,h=0;
				while (1) {
					h++;
					vis[u]=1;
					int qt=u;
					for (int j=0;j<(int)e[u].size();j++) {
						int v=e[u][j];
						if (vis[v])continue;
						u=v;
						break;
					}
					if (qt==u)break;
				}
				if (h==mx) {
					for (int i=1;i<=2*n;i++)vis[i]=0;
					u=i;
					while (1) {
						cout<<u<<" ";
						vis[u]=1;
						int qt=u;
						for (int j=0;j<(int)e[u].size();j++) {
							int v=e[u][j];
							if (vis[v])continue;
							u=v;
							break;
						}
						if (qt==u)break;
					}
					cout<<endl;
					return;
				}
			}
		return;
	}
	for (int i=1;i<=2*n;i++)vis[i]=0;
	for (int i=1;i<=2*n;i++)
		if (!vis[i]&&d[i]==1)dfs(i,0);
	for (int i=1;i<=2*n;i++)DFS(i,0,1);
	cout<<t1<<endl;
	for (int i=1;i<=t1;i++)cout<<dt[i]<<" ";
	cout<<endl;
}
/*
109
218
219
*/
signed main() {
	freopen("party.in","r",stdin);
	freopen("party.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}