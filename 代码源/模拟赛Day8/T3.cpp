#include<bits/stdc++.h>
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
constexpr int N=200+5,M=N*(N-1)+5;
int n,m,k,d[N][N];
struct edge{int u,v;}eg[M],fg[M];
struct node{
	int n,m;
	bitset<205>a[N];
}f;
inline node mul(node a,node b) {
	node c={};
	c.n=a.n;c.m=b.m;
	for (int i=1;i<=c.n;i++)
		c.a[i]=false;
	for (int i=1;i<=a.n;i++)
		for (int j=1;j<=a.m;j++) {
			if (!a.a[i][j])continue;
			c.a[i]|=b.a[j];
		}
	return c;
}
inline node qpow(node a,int b) {
	node res=a;
	b--;
	while (b) {
		if (b&1)res=mul(res,a);
		a=mul(a,a);
		b>>=1;
	}
	return res;
}
inline void solve() {
	cin>>n>>m;
	node f={};
	f.n=n;f.m=n;
	for (int i=1;i<=f.n;i++)
		f.a[i]=false;
	for (int i=1;i<=m;i++) {
		cin>>eg[i].u>>eg[i].v;
		f.a[eg[i].u][eg[i].v]=true;
	}
	cin>>k;
	for (int i=1;i<=k;i++) cin>>fg[i].u>>fg[i].v;
	int q,w;
	cin>>q>>w;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++)
			d[i][j]=-1;
	for (int qt=1;qt<=k+1;qt++) {
		node f_=f;
		if (qt!=1) {
			if (f.a[fg[qt-1].u][fg[qt-1].v])continue;
			f.a[fg[qt-1].u][fg[qt-1].v]=true;
		}
		node e=qpow(f,w),e_=qpow(f_,w);
		if (qt!=1) {
			for (int i=1;i<=n;i++)
				e.a[i]^=e_.a[i];
		}
		for (int i=1;i<=n;i++)
			for (auto j=e.a[i]._Find_first();j!=205;j=e.a[i]._Find_next(j))
				d[i][j]=qt-1;
	}
	for (int i=1;i<=q;i++) {
		int s,t;
		cin>>s>>t;
		cout<<d[s][t]<<endl;
	}
}
/*
109
218
219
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