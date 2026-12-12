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
int n,m,s,t,vis[N],dis[N];
vector<int>e[N];
inline void solve() {
	cin>>n>>m>>s>>t;
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
	}
	for (int i=1;i<=n;i++) {
		dis[i]=1e18;
		vis[i]=0;
	}
	priority_queue<pii,vector<pii>,greater<>>pq;
	pq.push({0,s});
	dis[s]=0;
	while (!pq.empty()) {
		pii qp=pq.top();
		pq.pop();
		int u=qp.second,ans=qp.first;
		if (vis[u])continue;
		vis[u]=1;
		int mn=1e18;
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i];
			mn=min(mn,v);
		}
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i],w=0;
			if (v!=mn)w=1;
			if (dis[v]>ans+w) {
				dis[v]=ans+w;
				pq.push({ans+w,v});
			}
		}
	}
	if (dis[t]==(int)1e18)cout<<-1<<endl;
	else cout<<dis[t]<<endl;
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