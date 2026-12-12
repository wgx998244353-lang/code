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
constexpr int N=1e3+5;
int s,k;
bitset<1000005>f[N],bt;
inline void solve() {
	cin>>s>>k;
	if (s%k==0) {
		write(k);
		putchar('\n');
		return;
	}
	if (s>=k*k) {
		write(max(1ll,k-2));
		putchar('\n');
		return;
	}
	bt=false;
	for (int i=0;i<=s;i++)bt[i]=true;
	for (int i=1;i<=k;i++)f[i]=false;
	for (int i=0;i<=s;i+=k)f[k][i]=true;
	for (int i=k;i>=2;i--) {
		if (f[i][s]) {
			write(i);
			putchar('\n');
			return;
		}
		if ((k-i)%2==1) {
			for (int j=(i-1);j<=s;j+=(i-1))
				f[i-1]|=(f[i]<<j);
		}
		else {
			for (int j=(i-1);j<=s;j+=(i-1))
				f[i-1]|=(f[i]>>j);
		}
		f[i-1]&=bt;
	}
	putchar('1');
	putchar('\n');
}
/*

*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}