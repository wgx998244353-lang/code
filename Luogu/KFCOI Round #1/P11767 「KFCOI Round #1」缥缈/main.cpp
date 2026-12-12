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
constexpr int N=2e5+5;
int n,m,q,fac[N],inv[N];
int C(int n_,int m_) {
	if (n_<0||m_<0||m_>n_)return 0;
	return mul(mul(fac[n_],inv[n_-m_]),inv[m_]);
}
inline void solve() {
    cin>>n>>m>>q;
	fac[0]=inv[0]=1;
	for (int i=1;i<=n;i++) {
		fac[i]=mul(fac[i-1],i);
		inv[i]=qpow(fac[i],mod-2);
	}
	for (int i=1;i<=q;i++) {
		int x,t;
		cin>>x>>t;
		int ans=0;
		if (n-t>x) {
			ans=add(ans,mul(max(x-t-1,0ll),C(t,m-1)));
			ans=add(ans,mul(min(x-1,t),C(t-1,m-1)));
			ans=add(ans,mul(n-t-x,C(t,m-1)));
			ans=add(ans,C(t,m));
		}
		else {
			ans=add(ans,mul(max(x-t-1,0ll),C(t,m-1)));
			ans=add(ans,mul(min(n-x+1,n-t),C(t-1,m-1)));
			ans=add(ans,C(t-1,m));
		}
		cout<<mul(ans,fac[m])<<endl;
	}
}
/*
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}