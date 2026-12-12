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
constexpr int N=2e5+5;
int n,k,a[N],f[N],dp[N][2];
inline void solve() {
	cin>>n>>k;
	for (int i=1;i<=n;i++)cin>>a[i];
	bool flag=false;
	for (int i=2;i<n;i++)
		if (a[i-1]==a[i+1]&&a[i-1]!=-1) {
			flag=true;
			break;
		}
	if (flag) {
		cout<<0<<endl;
		return;
	}
	dp[1][0]=k-1;dp[1][1]=k-2;
	dp[2][0]=mul(k-1,k-2);
	dp[2][1]=add(red(mul(k,k),mul(3,k)),3);
	for (int i=3;i<=n;i++) {
		dp[i][0]=add(mul(dp[i-1][0],k-2),mul(dp[i-2][0],k-1));
		dp[i][1]=add(mul(dp[i-1][1],k-2),mul(dp[i-2][1],k-1));
	}
	for (int i=1;i<=n;i+=2) {
		if (a[i]!=-1) {
			if (i==1)f[i]=1;
			else f[i]=f[i-2];
			continue;
		}
		if (i==1) {
			int r=i,sum=1;
			while (r+2<=n&&a[r+2]==-1) {
				sum++;
				r+=2;
			}
			if (r+2>n)f[r]=mul(k,qpow(k-1,sum-1));
			else f[r]=qpow(k-1,sum);
			i=r;
		}
		else {
			int r=i,sum=1;
			while (r+2<=n&&a[r+2]==-1) {
				sum++;
				r+=2;
			}
			if (r+2>n)f[r]=mul(f[i-2],qpow(k-1,sum));
			else {
				if (a[i-2]==a[r+2])f[r]=mul(f[i-2],dp[sum][0]);
				else f[r]=mul(f[i-2],dp[sum][1]);
			}
			i=r;
		}
	}
	for (int i=2;i<=n;i+=2) {
		if (a[i]!=-1) {
			if (i==2)f[i]=1;
			else f[i]=f[i-2];
			continue;
		}
		if (i==2) {
			int r=i,sum=1;
			while (r+2<=n&&a[r+2]==-1) {
				sum++;
				r+=2;
			}
			if (r+2>n)f[r]=mul(k,qpow(k-1,sum-1));
			else f[r]=qpow(k-1,sum);
			i=r;
		}
		else {
			int r=i,sum=1;
			while (r+2<=n&&a[r+2]==-1) {
				sum++;
				r+=2;
			}
			if (r+2>n)f[r]=mul(f[i-2],qpow(k-1,sum));
			else {
				if (a[i-2]==a[r+2])f[r]=mul(f[i-2],dp[sum][0]);
				else f[r]=mul(f[i-2],dp[sum][1]);
			}
			i=r;
		}
	}
	cout<<mul(f[n],f[n-1])<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}