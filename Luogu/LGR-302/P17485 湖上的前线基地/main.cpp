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
constexpr int N=20+5,M=(1ll<<20)+5;
int n,a[M],f[M],id[M];
inline void solve() {
	cin>>n;
	for (int i=0;i<(1ll<<n);i++)cin>>a[i];
	for (int i=0;i<(1ll<<n);i++) {
		f[i]=a[i];id[i]=i;
		for (int j=0;j<n;j++)
			if (i&(1ll<<j)&&f[i]>f[i^(1ll<<j)]) {
				f[i]=f[i^(1ll<<j)];
				id[i]=id[i^(1ll<<j)];
			}
	}
	int ans=0;
	cout<<(1ll<<n)-1<<endl;
	for (int i=0;i<(1ll<<n)-1;i++)
		if (id[i]==i) {
			cout<<i<<" "<<(1ll<<n)-1<<endl;
			ans+=a[i];
		}
		else {
			cout<<i<<" "<<id[i]<<endl;
			ans+=f[i];
		}
	cout<<ans<<endl;
}
/*
a[i]<l
r<a[i+1]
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