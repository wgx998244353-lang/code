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
constexpr int N=4e5+5,M=4e5+5;
int n,m,fa[N],g[N],t1;
struct node{int ans,len;}e[N];
node merge(node u,node v) {
	node x={};
	x.ans=add(mul(u.ans,g[v.len]),v.ans);
	x.len=u.len+v.len;
	return x;
}
int find(int x) {
	if (x==fa[x])return x;
	int fx=find(fa[x]);
	// e[x]=merge(e[x],e[fx]);
	e[x]=merge(e[x],e[fa[x]]);
	return fa[x]=fx;
}
inline void solve() {
	cin>>n>>m;
	g[0]=1;
	for (int i=1;i<=n;i++)g[i]=mul(g[i-1],10);
	for (int i=1;i<=n*2;i++) {
		fa[i]=i;
		e[i]={0,0};
	}
	t1=n;
	int sum=0;
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		int fu=find(u),fv=find(v);
		if (fu==fv)continue;
		t1++;
		node a=e[u],b=e[v];
		e[fu]=merge({i,1},b);
		e[fv]=merge({i,1},a);
		fa[fu]=fa[fv]=t1;
		sum++;
		if (sum==n-1)break;
	}
	for (int i=1;i<=n;i++) {
		int anc=find(i);
		cout<<e[i].ans<<endl;
	}
}
/*
每次建立一个虚点，在虚点当中存储标记
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}