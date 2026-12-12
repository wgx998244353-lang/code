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
constexpr int N=105;
int n,L,R,a[N],f[N][N][N],dp[N];
inline void solve() {
	n=read();
	memset(f,-0x3f,sizeof(f));
	for (int i=1;i<=n;i++) {a[i]=read();}
	L=read();R=read();
	for (int i=0;i<=n;i++) {f[i+1][i][0]=0;}
	for (int len=1;len<=n;len++) {
		for (int l=1;l+len-1<=n;l++) {
			int r=l+len-1;
			f[l][r][1]=f[l+1][r][0];
			for (int k=l+1;k<=r;k++) {
				if (a[k]!=a[l])continue;
				for (int sum=1;sum<=len;sum++)
					f[l][r][sum]=max(f[l][r][sum],f[l+1][k-1][0]+f[k][r][sum-1]);
			}
			for (int sum=L;sum<=R;sum++)
				f[l][r][0]=max(f[l][r][0],f[l][r][sum]+sum*sum);
		}
	}
	for (int i=1;i<=n;i++) {
		dp[i]=max(dp[i],dp[i-1]);
		for (int j=1;j<=i;j++)
			dp[i]=max(dp[i],dp[j-1]+f[j][i][0]);
	}
	write(dp[n]);
	putchar('\n');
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