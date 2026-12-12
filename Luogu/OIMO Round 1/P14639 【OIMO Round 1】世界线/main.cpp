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
constexpr int N=1e6+5;
int n,a[N],p[N],inv[N];
int C(int n,int m) {
	if (n<0||m<0||m>n)return 0;
	return mul(p[n],mul(inv[n-m],inv[m]));
}
inline void solve() {
	cin>>n;
	p[0]=inv[0]=1;
	for (int i=1;i<=n;i++) {
		p[i]=mul(p[i-1],i);
		inv[i]=qpow(p[i],mod-2);
	}
	for (int i=1;i<=n;i++)cin>>a[i];
	sort(a+1,a+n+1);
	if (a[1]==a[n]) {
		cout<<1<<endl;
		return;
	}
	int ans=0;
	for (int i=1;i<=n;i++) {
		int id=i;
		while (id<n&&a[id+1]==a[i])id++;
		for (int j=i;j<=id;j++)ans=add(ans,add(C(n-(id-j+1)-1,j-1),C(n-(j-i+1)-1,i-2)));
		i=id;
	}
	cout<<ans<<endl;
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