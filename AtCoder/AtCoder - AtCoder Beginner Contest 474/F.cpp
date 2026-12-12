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
int n,a[N];
inline void solve() {
	cin>>n;
	int ans=0,mx=0,id=0;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		mx=max(mx,a[i]);
	}
	for (int i=1;i<=n;i++) {
		for (int j=1;j*j<=n;j++)
			if (i%j==0) {
				if (a[j]>a[i]) {
					cout<<-1<<endl;
					return;
				}
				if (j*j!=i&&a[i/j]>a[i]) {
					cout<<-1<<endl;
					return;
				}
			}
	}
	ans=mx-a[1];
	for (int i=n;i>=2;i--) {
		if (a[i]>mx) {
			cout<<"-1"<<endl;
			return;
		}
		int q=mx-a[i];
		for (int j=1;j*j<=i;j++)
			if (i%j==0) {
				a[j]+=q;
				if (j*j!=i)a[i/j]+=q;
			}
	}
	if (a[1]!=mx)cout<<-1<<endl;
	else cout<<ans<<endl;
}
/*
1 2 1 0 1 2 1 2 1 0
1 2 1 0 -1 0 -1 0 -1 -2
1 2 3 2 1 2 1 2 1 0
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