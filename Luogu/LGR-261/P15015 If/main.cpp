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
constexpr int N=3e7+5,M=4e5+5;
int a,b,c,d,p[N],inv[N];
inline int C(int n,int m) {
	return mul(p[n],mul(inv[n-m],inv[m]));
}
inline void solve() {
	cin>>a>>b>>c>>d;
	int ans=0;
	for (int i=1;i<=b;i++) {
		if (i==1)ans=add(ans,mul(2,mul(c,mul(C(c+d-1,d-1),C(a+b,a-1)))));
		else if (i==2)ans=add(ans,mul(2,mul(C(c+d+1,d-1),C(a+b-2,a-1))));
		else ans=add(ans,mul(C(c+d+i-1,d-1),C(a+b-i,a-1)));
	}
	cout<<ans<<endl;
}
/*
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	p[0]=inv[0]=1;
	for (int i=1;i<=N-5;i++)p[i]=mul(p[i-1],i);
	inv[N-5]=qpow(p[N-5],mod-2);
	for (int i=N-6;i>=1;i--)inv[i]=mul(inv[i+1],i+1);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}