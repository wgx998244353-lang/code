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
constexpr int N=5e5+5;
int n,q,l[N],r[N],mn_r[N],mn_l[N];
inline void solve() {
	cin>>n>>q;
	for (int i=2;i<=n;i++)cin>>l[i];
	mn_l[n+1]=1e18;
	for (int i=n;i>=2;i--)mn_l[i]=min(mn_l[i+1],l[i]);
	mn_r[0]=1e18;
	for (int i=1;i<=n-1;i++) {
		cin>>r[i];
		mn_r[i]=min(mn_r[i-1],r[i]);
	}
	for (int i=1;i<=q;i++) {
		int s,t;
		cin>>s>>t;
		if (s<t) {
			if (s==1)cout<<r[s]<<endl;
			else cout<<min(r[s],l[s]+mn_r[s-1])<<endl;
		}
		if (s>t) {
			if (s==n)cout<<l[s]<<endl;
			else cout<<min(l[s],r[s]+mn_l[s+1])<<endl;
		}
	}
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
	// T=read();
	while (T--){solve();}
	return 0;
}