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
constexpr int N=2000+5;
int n,a[N][N],dp[N][N][2],sum[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++) {
			char c;
			cin>>c;
			if (c=='.')a[i][j]=1;
			else a[i][j]=0;
			sum[i]+=a[i][j];
			// a[i][j]+=a[i][j-1];
		}
	dp[0][0][0]=dp[0][0][1]=1;
	for (int i=0;i<=n;i++)
		for (int j=0;j<=n;j++) {
			if (i) {
				dp[i][j][1]=mul(dp[i-1][j][1],qpow(2,sum[i]));
				if (a[i][j])dp[i][j][1]=add(dp[i][j][1],mul(dp[i-1][j][0],qpow(2,sum[i]-1)));
			}
			if (j) {
				dp[i][j][0]=dp[i][j-1][0];
				if (a[i][j])dp[i][j][0]=add(dp[i][j][0],mul(dp[i][j-1][1],qpow(2,mod-2)));
			}
		}
	cout<<add(dp[n][n][0],dp[n][n][1])<<endl;
}
/*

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