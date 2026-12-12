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
constexpr int N=200+5;
int n,m,X,f[N][N],a[N],h[N][N],dt;
inline void solve() {
	n=read();m=read();X=read();
	dt=m/gcd(m,X);
	for (int i=1;i<=n;i++)a[i]=read();
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++)
			h[i][j]=read();
	for (int i=0;i<=n;i++) {
		for (int j=0;j<=dt;j++) {
			f[i][j]=-1e18;
		}
	}
	f[0][0]=0;
	for (int i=1;i<=n;i++)
		for (int j=0;j<dt;j++) {
			for (int id=a[i],k=0;k<dt;id+=X,k++) {
				int new_j=j+k;
				if(id>m)id-=m;
				if (new_j>=dt)new_j-=dt;
				f[i][new_j]=max(f[i][new_j],f[i-1][j]+h[i][id]);
			}
			for (int id=a[i],k=0;k<dt;id-=X,k++) {
				int new_j=j-k+dt;
				if(id<=0)id+=m;
				if (new_j>=dt)new_j-=dt;
				f[i][new_j]=max(f[i][new_j],f[i-1][j]+h[i][id]);
			}
		}
	write(f[n][0]);
	putchar('\n');
}
/*
109
218
219
*/
signed main() {
	freopen("liel1a.in","r",stdin);
	freopen("liel1a.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}