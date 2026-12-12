#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
int mod;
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
int n,C[N][N],g[N],h[N];
inline void solve() {
	n=read();
	int ans=0;
	for (int i=0;i<=n;i+=2) {
		// write(h[n-i]);
		// putchar('\n');
		ans=add(ans,mul(mul(C[n][i],g[i]),h[n-i]));
	}
	write(ans);
	putchar('\n');
}
/*
h(n)=1+Σ C(n,i)*(2^(n-i)-1)^i
g(n)=C(n,n/2)*(n/2)!
f(n)=Σ C(n,2*k)*g(2*k)*h(n-2*k)
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();mod=read();
	for (int i=0;i<=1000;i++)C[i][0]=1;
	for (int i=1;i<=1000;i++)
		for (int j=1;j<=i;j++)
			C[i][j]=add(C[i-1][j],C[i-1][j-1]);
	g[0]=1;
	for (int i=2;i<=1000;i+=2)g[i]=mul(g[i-2],i-1);
	for (int i=0;i<=1000;i++) {
		h[i]=1;
		for (int j=1;j<=i;j++) {
			h[i]=add(h[i],mul(C[i][j],qpow(red(qpow(2,i-j),1),j)));
			// cout<<i<<" "<<j<<" "<<h[i]<<endl;
		}
	}
	while (T--){solve();}
	return 0;
}