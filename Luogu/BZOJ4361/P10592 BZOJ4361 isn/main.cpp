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
		mul(a,a);
		b>>=1;
	}
	return s;
}
constexpr int N=2e3+5;
int n,g[N],f[N][N],q[N],b[N];
struct edge{int s,id;}e[N];
bool cmp(edge e,edge f){return e.s<f.s;}
int lowbit(int x){return x&-x;}
struct BIT {
	int ans[N];
	void modify(int x,int s) {
		while (x<=n) {
			ans[x]=add(ans[x],s);
			x+=lowbit(x);
		}
	}
	int query(int x) {
		int s=0;
		while (x) {
			s=add(s,ans[x]);
			x-=lowbit(x);
		}
		return s;
	}
}bit[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>e[i].s;
		e[i].id=i;
	}
	sort(e+1,e+n+1,cmp);
	e[0].s=-1e18;
	for (int i=1;i<=n;i++) {
		if (e[i].s==e[i-1].s)b[e[i].id]=b[e[i-1].id];
		else b[e[i].id]=b[e[i-1].id]+1;
	}
	for (int i=1;i<=n;i++) {
		f[i][1]=1;
		for (int j=2;j<=i;j++)
			f[i][j]=bit[j-1].query(b[i]);
		for (int j=1;j<=i;j++)
			bit[j].modify(b[i],f[i][j]);
	}
	q[0]=1;
	for (int i=1;i<=n;i++)q[i]=mul(q[i-1],i);
	for (int i=1;i<=n;i++)
		for (int j=i;j<=n;j++)
			g[i]=add(g[i],mul(f[j][i],q[n-i]));
	int ans=0;
	for (int i=1;i<=n;i++)
		ans=add(ans,red(g[i],mul(g[i+1],i+1)));
	cout<<ans<<endl;
}
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}