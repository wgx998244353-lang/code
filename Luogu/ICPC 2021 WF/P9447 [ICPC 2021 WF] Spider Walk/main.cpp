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
constexpr int N=2e5+5,M=5e5+5;
int n,m,s,f[N],g[N],ans[N];
set<int>st_a,st_b;
struct edge{int d,t;}e[M];
bool cmp(edge e,edge f){return e.d>f.d;}
void modify(int id,int op){
	if(g[id]==1&&op!=1)st_a.insert(id);
	if(g[id]!=1&&op==1)st_a.erase(id);
	if(g[id]==-1&&op!=-1)st_b.insert(id);
	if(g[id]!=-1&&op==-1)st_b.erase(id);
	g[id]=op;
}
inline void solve() {
	cin>>n>>m>>s;
	for (int i=1;i<=m;i++)cin>>e[i].d>>e[i].t;
	for (int i=1;i<=n;i++)f[i]=min(abs(s-i),n-abs(s-i));
	sort(e+1,e+m+1,cmp);
	for (int i=1;i<=n;i++) {
		g[i]=f[i]-f[(i-2+n)%n+1];
		if (g[i]!=1)st_a.insert(i);
		if (g[i]!=-1)st_b.insert(i);
	}
	for (int i=1;i<=m;i++) {
		int x=e[i].t,y=x%n+1;
		if (s==x)s=y;
		else if (s==y)s=x;
		if (!g[y])continue;
		if (g[y]==1) {
			auto it=st_a.upper_bound(y);
			if (it==st_a.end())it=st_a.begin();
			int op=0;
			if (!g[*it])op=1;
			modify(*it,op);
			if (g[x]==1)modify(y,0);
			else {
				op=0;
				if (!g[x])op=1;
				modify(x,op);
				modify(y,-1);
			}
		}
		else {
			auto it=st_b.lower_bound(y);
			if (it!=st_b.begin())it--;
			else {
				it=st_b.end();
				it--;
			}
			int op=-1;
			if (g[*it])op=0;
			modify(*it,op);
			int z=y%n+1;
			if (g[z]==-1)modify(y,0);
			else {
				modify(y,1);
				op=-1;
				if (g[z])op=0;
				modify(z,op);
			}
		}
	}
	for (int i=s-1;i>=1;i--)ans[i]=ans[i+1]-g[i+1];
	for (int i=s+1;i<=n;i++)ans[i]=ans[i-1]+g[i];
	for (int i=1;i<=n;i++)cout<<ans[i]<<endl;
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