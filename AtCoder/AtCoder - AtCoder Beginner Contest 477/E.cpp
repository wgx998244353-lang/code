#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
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
constexpr int N=1e6+5;
int n,q,dis[N],vis[N],a[N];
struct edge{int v,w;};
vector<edge>e[N];
void dij() {
	for (int i=1;i<=n+1;i++) {
		dis[i]=1e18;
		vis[i]=0;
	}
	priority_queue<pii,vector<pii>,greater<> >pq;
	pq.push({0,n+1});
	dis[n+1]=0;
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
				pq.push({dis[v],v});
			}
		}
	}
}
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		int u=i,v=i%n+1;
		e[u].push_back({v,a[i]});
		e[v].push_back({u,a[i]});
	}
	for (int i=1;i<=n;i++) {
		int b;
		cin>>b;
		int u=i,v=n+1;
		e[u].push_back({v,b});
		e[v].push_back({u,b});
	}
	dij();
	// for (int i=1;i<=n;i++)cout<<dis[i]<<" ";
	// cout<<endl;
	for (int i=n+1;i<=n*2;i++)a[i]=a[i-n];
	for (int i=1;i<=n*2;i++)a[i]+=a[i-1];
	for (int i=1;i<=q;i++) {
		int s,t;
		cin>>s>>t;
		if (s==n+1)cout<<dis[t]<<endl;
		else if (t==n+1)cout<<dis[s]<<endl;
		else {
			int ans=dis[t]+dis[s];
			if (s>t)swap(s,t);
			ans=min(ans,min(a[t-1]-a[s-1],a[s+n-1]-a[t-1]));
			cout<<ans<<endl;
		}
	}
}
/*
a[i]<l
r<a[i+1]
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