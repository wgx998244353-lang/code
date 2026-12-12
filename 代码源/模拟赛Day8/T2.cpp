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
constexpr int N=5000+5,M=(1ll<<5)+5;
int n,m,K,q,p[11],dis[M][N],vis[M][N],t[N];
struct edge{int v_m,v_n,w;};
vector<edge>e[M][N];
inline void solve() {
	cin>>n>>m>>K;
	for (int i=1;i<=K;i++) {
		cin>>t[i];
		t[i]++;
	}
	for (int i=1;i<=m;i++) {
		int u,v,w;
		cin>>u>>v>>w;
		u++;v++;
		for (int j=0;j<(1ll<<5);j++) {
			for (int k=1;k<=5;k++)
				if (j&(1ll<<(k-1)))
					e[j^(1ll<<(k-1))][v].push_back({j,u,w-w*k/10});
			e[j][v].push_back({j,u,w});
		}
	}
	for (int i=0;i<(1ll<<5);i++)
		for (int j=1;j<=n;j++) {
			dis[i][j]=1e18;
			vis[i][j]=0;
		}
	priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<>>pq;
	for (int i=1;i<=K;i++) {
		pq.push({0,{0,t[i]}});
		dis[0][t[i]]=0;
	}
	while (!pq.empty()) {
		pair<int,pii>qp=pq.top();
		pq.pop();
		int s=qp.first,u_m=qp.second.first,u_n=qp.second.second;
		if (vis[u_m][u_n])continue;
		vis[u_m][u_n]=1;
		for (int i=0;i<(int)e[u_m][u_n].size();i++) {
			int v_m=e[u_m][u_n][i].v_m,v_n=e[u_m][u_n][i].v_n,w=e[u_m][u_n][i].w;
			if (dis[v_m][v_n]>s+w) {
				dis[v_m][v_n]=s+w;
				pq.push({s+w,{v_m,v_n}});
			}
		}
	}
	cin>>q;
	while (q--){
		int S;
		cin>>S;
		for (int j=1;j<=5;j++)cin>>p[j];
		S++;
		int mn=1e18;
		for (int i=0;i<(1ll<<5);i++) {
			int f=0;
			for (int j=1;j<=5;j++)
				if (i&(1ll<<(j-1))&&p[j]==-1) {
					f=1;
					break;
				}
			if (f)continue;
			int s_=0;
			for (int j=1;j<=5;j++)
				if (i&(1ll<<(j-1)))s_+=p[j];
			mn=min(mn,s_+dis[i][S]);
		}
		if (mn!=1e18)cout<<mn<<endl;
		else cout<<-1<<endl;
	}
}
/*
1600000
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