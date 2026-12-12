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
inline int lcm(int a,int b) {return a/gcd(a,b)*b;}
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
constexpr int N=250+5,M=(1ll<<15)+5;
int n,m,a[N][N],b[N][N],f[2][N][M][2][3];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++) {
			char c;
			cin>>c;
			if (c=='x')a[i][j]=1;
			else a[i][j]=0;
		}
	if (n<m) {
		for (int i=1;i<=n;i++)
			for (int j=1;j<=m;j++)
				b[j][i]=a[i][j];
		swap(n,m);
		for (int i=1;i<=n;i++)
			for (int j=1;j<=m;j++)
				a[i][j]=b[i][j];
	}
	for (int i=0;i<2;i++)
		for (int j=1;j<=m+1;j++)
			for (int s=0;s<(1ll<<m);s++)
				for (int q=0;q<2;q++)
					for (int p=0;p<2;p++)
						f[i][j][s][q][p]=0;
	f[1][1][0][0][0]=1;
	for (int i=1;i<=n;i++) {
		for (int j=1;j<=m;j++) {
			if (a[i][j]) {
				for (int s=0;s<(1ll<<m);s++)
					for (int q=0;q<2;q++)
						for (int p=0;p<2;p++)
							f[i%2][j+1][(s|(1ll<<(j-1)))^(1ll<<(j-1))][0][p]=add(f[i%2][j+1][(s|(1ll<<(j-1)))^(1ll<<(j-1))][0][p],f[i%2][j][s][q][p]);
			}
			else {
				for (int s=0;s<(1ll<<m);s++)
					for (int q=0;q<2;q++)
						for (int p=0;p<2;p++)
							f[i%2][j+1][s|(1ll<<(j-1))][1][p]=add(f[i%2][j+1][s|(1ll<<(j-1))][1][p],f[i%2][j][s][q][p]);
				for (int s=0;s<(1ll<<m);s++)
					for (int q=0;q<2;q++)
						for (int p=0;p<2;p++)
							f[i%2][j+1][s][q][p+(!((!!(s&(1ll<<(j-1))))|q))]=add(f[i%2][j+1][s][q][p+(!((!!(s&(1ll<<(j-1))))|q))],f[i%2][j][s][q][p]);
			}
		}
		for (int j=1;j<=m+1;j++)
			for (int s=0;s<(1ll<<m);s++)
				for (int q=0;q<2;q++)
					for (int p=0;p<2;p++)
						f[(i+1)%2][j][s][q][p]=0;
		for (int s=0;s<(1ll<<m);s++)
			for (int q=0;q<2;q++)
				for (int p=0;p<2;p++)
					f[(i+1)%2][1][s][0][p]=add(f[(i+1)%2][1][s][0][p],f[i%2][m+1][s][q][p]);
	}
	int ans=0;
	for (int s=0;s<(1ll<<m);s++)
		for (int p=0;p<2;p++)
			ans=add(ans,f[(n+1)%2][1][s][0][p]);
	cout<<ans<<endl;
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