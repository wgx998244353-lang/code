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
int n,s[N],d[N],t1,qt[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>s[i];
	sort(s+1,s+n+1);
	for (int i=1;i<n;i++)d[++t1]=s[i+1]-s[i];
	sort(d+1,d+t1+1);
	for (int i=1;i<=t1;i++)qt[i]=qt[i-1]+d[i];
	int q;
	cin>>q;
	while (q--) {
		int l,r;
		cin>>l>>r;
		int len=r-l+1;
		int L=1,R=t1;
		while (L<=R) {
			int mid=(L+R)/2;
			if (d[mid]<=len)L=mid+1;
			else R=mid-1;
		}
		cout<<qt[R]+(n-R)*len<<" ";
	}
	cout<<endl;
}
/*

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