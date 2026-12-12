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
constexpr int N=2e5+5;
int n,m,dis_1[N],dis_2[N],id_1[N],id_2[N];
struct edge{int v,col;};
vector<edge>Edge[N];
map<int,int>dp[N];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v,col;
		cin>>u>>v>>col;
		Edge[u].push_back({v,col});
	}
	for (int i=1;i<=n;i++)dis_1[i]=dis_2[i]=1e18;
	dis_1[1]=dis_2[1]=0;
	id_1[1]=id_2[1]=0;
	queue<int>q;
	q.push(1);
	while (!q.empty()) {
		int u=q.front();
		q.pop();
		for (int i=0;i<(int)Edge[u].size();i++) {
			int v=Edge[u][i].v,col=Edge[u][i].col;
			int val=dis_1[u];
			if (id_1[u]==col)val=dis_2[u];
			if (dp[v].count(col)&&dp[v][col]<=val+1)continue;
			dp[v][col]=val+1;
			if (dis_1[v]>val+1) {
				if (id_1[v]!=col) {
					dis_2[v]=dis_1[v];
					id_2[v]=id_1[v];
				}
				dis_1[v]=val+1;
				id_1[v]=col;
				q.push(v);
			}
			else if (id_1[v]!=col&&dis_2[v]>val+1) {
				dis_2[v]=val+1;
				id_2[v]=col;
				q.push(v);
			}
		}
	}
	if (dis_1[n]==(int)1e18)cout<<-1<<endl;
	else cout<<dis_1[n]<<endl;
}
/*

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