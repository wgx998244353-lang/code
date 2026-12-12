#include<bits/stdc++.h>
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
constexpr int N_=2000+5;
struct edge{int v;long long int d;};
vector<edge>e[N_];
vector<pii>ft;
int rk[N_],sa[N_],f[N_][31];
long long int ans[N_][31];
bool cmp(int a,int b) {
	if (ft[a].first!=ft[b].first)return ft[a].first>ft[b].first;
	return ft[a].second<ft[b].second;
}
long long int calculate_diamonds(int N, int M, int K, std::vector<int> u, std::vector<int> v, std::vector<int> d) {
	for (int i=0;i<M;i++) {
		int U=u[i],V=v[i];
		long long int D=d[i];
		e[U].push_back({V,D});
	}
	for (int i=0;i<N;i++) {
		vector<edge>Edge;
		long long int mx=0;
		for (int j=0;j<(int)e[i].size();j++) {
			int V=e[i][j].v;
			long long int D=e[i][j].d;
			mx=max(mx,D);
		}
		for (int j=0;j<(int)e[i].size();j++) {
			int V=e[i][j].v;
			long long int D=e[i][j].d;
			if (D==mx)Edge.push_back(e[i][j]);
		}
		e[i].swap(Edge);
	}
	for (int i=0;i<N;i++)e[N].push_back({i,0});
	for (int i=0;i<=N;i++) {
		rk[i]=1;
		sa[i]=i;
	}
	for (int i=0;i<=N;i++)f[i][0]=-1;
	for (int qt=0;qt<N;qt++) {
		ft.assign(N+1,{0,0});
		for (int i=0;i<=N;i++) {
			for (int j=0;j<(int)e[i].size();j++) {
				int V=e[i][j].v;
				long long int D=e[i][j].d;
				if (f[i][0]==-1||rk[f[i][0]]>rk[V]) {
					f[i][0]=V;
					ans[i][0]=D;
				}
			}
			ft[i]={ans[i][0],rk[f[i][0]]};
		}
		sort(sa,sa+N+1,cmp);
		rk[sa[0]]=1;
		for (int i=1;i<=N;i++) {
			if (ft[sa[i]]==ft[sa[i-1]])rk[sa[i]]=rk[sa[i-1]];
			else rk[sa[i]]=rk[sa[i-1]]+1;
		}
	}
	for (int i=1;i<=30;i++)
		for (int j=0;j<=N;j++) {
			f[j][i]=f[f[j][i-1]][i-1];
			ans[j][i]=ans[j][i-1]+ans[f[j][i-1]][i-1];
		}
	K++;
	long long int ans_=0;
	int id=N;
	for (int i=30;i>=0;i--)
		if ((1<<i)<=K) {
			K-=(1<<i);
			ans_+=ans[id][i];
			id=f[id][i];
		}
	return ans_;
}