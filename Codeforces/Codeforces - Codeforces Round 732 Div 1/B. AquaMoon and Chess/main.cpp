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
constexpr int N=1e5+5;
int n,a[N],q[N],p[N];
int C(int n,int m) {
	if (n<m)return 0;
	return mul(mul(q[n],p[n-m]),p[m]);
}
inline void solve() {
	n=read();
	for (int i=1;i<=n;i++) {
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	q[0]=p[0]=1;
	for (int i=1;i<=n;i++) {
		q[i]=mul(q[i-1],i);
		p[i]=qpow(q[i],mod-2);
	}
	int f=1;
	for (int i=2;i<=n;i++) {
		if (a[i]==a[i-1]&&a[i]) {
			f=0;
			break;
		}
	}
	if (f) {
		putchar('1');
		putchar('\n');
		return;
	}
	int sum=0,sum_=0,len=0;
	for (int i=1;i<=n+1;i++) {
		if (i==n+1||!a[i]) {
			sum_+=len/2;
			sum+=len/2;
			if (i!=n+1)sum++;
			len=0;
		}
		else len++;
	}
	write(C(sum,sum_));
	putchar('\n');
}
/*
011011
011110
110110
111100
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