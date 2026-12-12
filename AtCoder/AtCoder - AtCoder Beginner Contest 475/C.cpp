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
constexpr int N=8e3+5;
int n,s,l,a[N];
int ans(int l,int r){return a[r-1]-a[l-1];}
inline void solve() {
	cin>>n>>s>>l;
	for (int i=1;i<n;i++) {
		cin>>a[i];
		a[i]+=a[i-1];
	}
	int mx=1;
	for (int i=s;i>=1;i--) {
		int len=l-ans(i,s);
		if (len<0)break;
		if (len<ans(i,s)) {
			mx=max(mx,i-s+1);
			continue;
		}
		int L=s,R=n;
		while (L<=R) {
			int mid=(L+R)/2;
			if (ans(i,mid)<=len)L=mid+1;
			else R=mid-1;
		}
		mx=max(mx,R-i+1);
	}
	for (int i=s;i<=n;i++) {
		int len=l-ans(s,i);
		if (len<0)break;
		if (len<ans(s,i)) {
			mx=max(mx,i-s+1);
			continue;
		}
		int L=1,R=s;
		while (L<R) {
			int mid=(L+R)/2;
			if (ans(mid,i)>len)L=mid+1;
			else R=mid;
		}
		mx=max(mx,i-L+1);
	}
	cout<<mx<<endl;
}
/*
8

1-2-3-4-5-6-7-8-9
 5 4 9 2 3 6 1 4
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