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
constexpr int N=1e5+5;
int n,a[N*4],b[N*4],c[N*4],vis[N*4],vq[N*4],t1;
struct edge{int v,a,b;};
vector<edge>e[N*4];
void dfs(int u) {
	vq[u]=1;
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i].v,a=e[u][i].a,b=e[u][i].b;
		if (vq[v])continue;
		if (u<=n) {cout<<u<<" "<<b<<" "<<a<<endl;}
		dfs(v);
	}
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>a[i]>>b[i];
		if ((a[i]+b[i])%2!=0)c[(a[i]+b[i])%(2*n)]++;
	}
	int ans=-1e18,id=-1;
	for (int i=1;i<2*n;i+=2) {
		if (c[i]>ans) {
			ans=c[i];
			id=i;
		}
	}
	cout<<n-ans<<endl;
	for (int i=1;i<=n;i++) {
		if ((a[i]+b[i])%2!=0&&(a[i]+b[i])%(2*n)==id)continue;
		int q_1=a[i],p_1=(id-a[i]+2*n)%(2*n);
		if (!vis[q_1]&&!vis[p_1]) {
			t1++;
			vis[q_1]=vis[p_1]=t1;
		}
		int q_2=b[i],p_2=(id-b[i]+2*n)%(2*n);
		if (!vis[q_2]&&!vis[p_2]) {
			t1++;
			vis[q_2]=vis[p_2]=t1;
		}
		e[vis[q_1]+n].push_back({i,0,0});
		e[vis[q_2]+n].push_back({i,0,0});
		e[i].push_back({vis[q_1]+n,p_1,b[i]});
		e[i].push_back({vis[q_2]+n,p_2,a[i]});
	}
	for (int i=1;i<=n;i++) {
		if ((a[i]+b[i])%2!=0&&(a[i]+b[i])%(2*n)==id)continue;
		if (!vq[i])dfs(i);
	}
}
/*
*/
signed main() {
	freopen("popipa.in","r",stdin);
	freopen("popipa.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}