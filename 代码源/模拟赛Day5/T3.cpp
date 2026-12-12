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
constexpr int N=2e6+5,p=131;
int n,k,bt[N],t1;
inline void solve() {
	t1=0;
	cin>>n>>k;
	int ans=0;
	for (int i=0;i<(1ll<<n);i++) {
		int dq=0,qt=0;
		for (int j=1;j<=k;j++)
			if (i&(1ll<<(j-1)))dq++;
		qt=dq;
		for (int j=2;j<=n;j++) {
			int dt=(j+k-2)%n+1;
			if (i&(1ll<<(j-2)))dq--;
			if (i&(1ll<<(dt-1)))dq++;
			qt=add(mul(qt,p),dq);
		}
		bt[++t1]=qt;
	}
	sort(bt+1,bt+t1+1);
	bt[0]=-1e18;
	for (int i=1;i<=t1;i++)
		if (bt[i]!=bt[i-1])ans++;
	cout<<ans<<endl;
}
/*

*/
signed main() {
	freopen("Crazy.in","r",stdin);
	freopen("Crazy.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}