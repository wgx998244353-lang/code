#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1048573;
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
constexpr int N=1e6+5;
string s;
int n,k,a[N],f[N],dp[N],h[N];
void work1() {
	cin>>n>>k;
	f[0]=1;
	for (int i=1;i<=n+k;i++) {
		int x;
		cin>>x;
		for (int j=k;j>=1;j--)
			f[j]=red(f[j],mul(f[j-1],x));
	}
	for (int i=1;i<=k;i++)cout<<f[i]<<" ";
	cout<<endl;
}
void work2() {
	cin>>n>>k;
	f[0]=1;
	for (int i=1;i<=k;i++)cin>>f[i];
	dp[0]=1;
	for (int i=1;i<=n;i++) {
		int x;
		cin>>x;
		for (int j=k;j>=1;j--)
			dp[j]=red(dp[j],mul(dp[j-1],x));
	}
	h[0]=1;
	for (int i=1;i<=k;i++) {
		h[i]=f[i];
		for (int j=1;j<=i;j++)
			h[i]=red(h[i],mul(h[i-j],dp[j]));
	}
	for (int i=1;i<=(int)(1e6);i++) {
		int x=0;
		for (int j=0;j<=k;j++)
			x=add(h[j],mul(x,i));
		if (!x)cout<<i<<" ";
	}
	cout<<endl;
}
inline void solve() {
	cin>>s;
	if (s=="first")work1();
	else work2();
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