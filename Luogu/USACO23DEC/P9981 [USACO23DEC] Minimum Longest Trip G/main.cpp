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
int n,m,rd[N],vis[N],dis[N],Val[N];
pii ans[N];
vector<pii>vt[N];
struct node{int v,w;};
vector<node>Edge[N];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v,w;
		cin>>u>>v>>w;
		Edge[v].push_back({u,w});
		rd[u]++;
	}
	priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<>>pq;
	for (int i=1;i<=n;i++)
		if (!rd[i]) {
			pq.push({1,{i,0}});
			dis[i]=0;Val[i]=0;
		}
	int s=0;
	while (!pq.empty()) {
		priority_queue<pair<pii,pii>,vector<pair<pii,pii>>,greater<>>qt;
		while (!pq.empty()) {
			pair<int,pii>p=pq.top();
			pq.pop();
			int u=p.second.first,rk=p.first,val=p.second.second;
			for (int i=0;i<(int)Edge[u].size();i++) {
				int v=Edge[u][i].v,w=Edge[u][i].w;
				rd[v]--;
				if (dis[v]<s+1) {
					dis[v]=s+1;
					Val[v]=val+w;
					ans[v]={w,rk};
				}
				else if (dis[v]==s+1) {
					if (ans[v]>pii{w,rk}) {
						ans[v]=pii{w,rk};
						Val[v]=val+w;
					}
				}
				if (!rd[v])qt.push({ans[v],{v,Val[v]}});
			}
		}
		pii get_w={};
		int id=1;
		while (!qt.empty()) {
			pair<pii,pii>pt=qt.top();
			qt.pop();
			if (get_w!=pt.first)id++;
			pq.push({id,{pt.second.first,pt.second.second}});
		}
		s++;
	}
	for (int i=1;i<=n;i++)cout<<dis[i]<<" "<<Val[i]<<endl;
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