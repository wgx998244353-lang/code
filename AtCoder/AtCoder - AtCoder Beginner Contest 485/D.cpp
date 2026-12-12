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
constexpr int N=3e5+5;
int n,a[N],sum[N][3];
string s;
bool Check(int l,int r) {
	if (sum[r][0]==sum[l-1][0]||sum[r][1]==sum[l-1][1]||sum[r][2]==sum[l-1][2])return false;
	return true;
}
inline void solve() {
	cin>>n>>s;
	s=" "+s;
	for (int i=1;i<=n;i++)a[i]=s[i]-'A';
	for (int i=1;i<=n;i++) {
		for (int j=0;j<3;j++)sum[i][j]=sum[i-1][j];
		sum[i][a[i]]++;
	}
	int ans=0;
	for (int i=1;i<=n;i++) {
		// cout<<sum[i][0]<<" "<<sum[i][1]<<" "<<sum[i][2]<<endl;
		if (!Check(1,i))continue;
		int L=i+1,R=n;
		while (L<R) {
			int mid=(L+R)/2;
			if (!Check(i+1,mid))L=mid+1;
			else R=mid;
		}
		int l=i+1,r=n;
		while (l<=r) {
			int mid=(l+r)/2;
			if (Check(mid,n))l=mid+1;
			else r=mid-1;
		}
		// cout<<i<<" "<<L<<" "<<r<<endl;
		if (L<r)ans+=r-L;
	}
	cout<<ans<<endl;
}
/*

*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}