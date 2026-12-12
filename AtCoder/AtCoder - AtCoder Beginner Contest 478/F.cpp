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
constexpr int N=2e5+5;
int n,a[N],st[N][21],log_2[N];
int ans_mx(int l,int r) {
	int lg=log_2[r-l+1];
	return max(st[l][lg],st[r-(1ll<<lg)+1][lg]);
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		st[i][0]=a[i];
		if (i!=1)log_2[i]=log_2[i/2]+1;
	}
	for (int j=1;j<=20;j++)
		for (int i=1;i+(1ll<<j)-1<=n;i++)
			st[i][j]=max(st[i][j-1],st[i+(1ll<<(j-1))][j-1]);
	int ans=1;
	for (int i=3;i<=n;i++) {
		if (a[i-1]>a[i])continue;
		int l=2,r=i-1;
		while (l<r) {
			int mid=(l+r)/2;
			if (ans_mx(mid,i-1)>a[i])l=mid+1;
			else r=mid;
		}
		ans=mul(ans,i-l+1);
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