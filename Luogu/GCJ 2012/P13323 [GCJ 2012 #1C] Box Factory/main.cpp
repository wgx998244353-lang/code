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
constexpr int N=100+5;
int n,m,f[N][N],g[N][N],h[N][N],a_1[N],a_2[N],b_1[N],b_2[N],opt;
inline void solve() {
	for (int i=0;i<=n+1;i++) {
		for (int j=0;j<=m+1;j++) {
			f[i][j]=0;
		}
	}
	for (int i=0;i<=100;i++) {
		for (int j=0;j<=n;j++) {
			g[i][j]=0;
		}
		for (int j=0;j<=m;j++) {
			h[i][j]=0;
		}
	}
	n=read();m=read();
	for (int i=1;i<=n;i++) {
		a_1[i]=read();b_1[i]=read();
		g[b_1[i]][i]+=a_1[i];
	}
	for (int i=1;i<=m;i++) {
		a_2[i]=read();b_2[i]=read();
		h[b_2[i]][i]+=a_2[i];
	}
	for (int i=1;i<=100;i++) {
		for (int j=1;j<=n;j++) {
			g[i][j]+=g[i][j-1];
		}
		for (int j=1;j<=m;j++) {
			h[i][j]+=h[i][j-1];
		}
	}
	int mx=0;
	f[1][1]=0;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++) {
			if (b_1[i]==b_2[j]) {
				for (int k_1=j;k_1<=m;k_1++)
					for (int k_2=i;k_2<=n;k_2++) {
						if (b_1[k_2]!=b_2[k_1]||b_1[k_2]!=b_1[i]){continue;}
						f[k_2+1][k_1+1]=max(f[k_2+1][k_1+1],f[i][j]+min(g[b_1[i]][k_2]-g[b_1[i]][i-1],h[b_1[i]][k_1]-h[b_1[i]][j-1]));
					}
			}
			else {
				f[i+1][j]=max(f[i+1][j],f[i][j]);
				f[i][j+1]=max(f[i][j+1],f[i][j]);
			}
		}
	for (int i=1;i<=n+1;i++)
		for (int j=1;j<=m+1;j++)
			mx=max(mx,f[i][j]);
	opt++;
	printf("Case #");
	write(opt);
	printf(": ");
	write(mx);
	putchar('\n');
}
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}