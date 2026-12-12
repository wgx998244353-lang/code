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
constexpr int N=5e5+5,M=2e3+5;
int a,b,c,d;
int ans(int x) {
	int ans=x*a;
	int l=1,r=x;
	while (l<=r) {
		int mid=(l+r)/2;
		if ((mid-1)*d+c<=(x-1)*d)l=mid+1;
		else r=mid-1;
	}
	ans-=c*r*b;
	ans-=((x-1)*d-(l-1)*d)*(((x-1)*d-(l-1)*d)/d+1)/2*b;
	return ans;
}
inline void solve() {
	cin>>a>>b>>c>>d;
	if (a>b*c) {
		cout<<-1<<endl;
		return;
	}
	int l=1,r=c/d+1;
	while (r-l>2) {
		int mid_1=l+(r-l)/3;
		int mid_2=r-(r-l)/3;
		if (ans(mid_1)<ans(mid_2))l=mid_1;
		else r=mid_2;
		// cout<<l<<" "<<r<<endl;
	}
	int mx=0;
	for (int i=l;i<=r;i++)mx=max(mx,ans(i));
	cout<<mx<<endl;
}
/*
4 5 2 2 4 1 0
0 1 0 0 0 1 0
4 5 2 5 4 1 0
0 1 0 1 0 1 0
0 1 2 3 4 5 6
2
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}