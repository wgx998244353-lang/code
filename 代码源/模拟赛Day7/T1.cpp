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
constexpr int N=2e6+5;
int n,k,p[N],g[N];
inline bool ck(int x) {
	if (p[2]-p[1]>x)return false;
	int ld=2,rd=2,t1=0,dt=1,qt=1;
	if(n==1)return true;
	for (int i=4;i<=n*k*2;i++)
		if (p[i]-p[i-1]<=x)g[++t1]=i;
	for (int i=4;i<=n*k*2;i++) {
		int L=ld+2,R=rd+2*k;
		while(qt<=t1&&g[qt]<L)qt++;
		if(qt==t1+1)return false;
		if (g[qt]>R)return false;
		ld=g[qt];
		rd+=2*k;
		dt++;
		if (dt==n)break;
	}
	return true;
}
inline void solve() {
	n=read();k=read();
	for (int i=1;i<=n*k*2;i++)p[i]=read();
	sort(p+1,p+n*k*2+1);
	int l=0,r=1e9;
	while (l<r) {
		int mid=(l+r)/2;
		if (!ck(mid))l=mid+1;
		else r=mid;
	}
	write(r);
	putchar('\n');
}
/*
109
218
219
*/
signed main() {
	freopen("crystal.in","r",stdin);
	freopen("crystal.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}