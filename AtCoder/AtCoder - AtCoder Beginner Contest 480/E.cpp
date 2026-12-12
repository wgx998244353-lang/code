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
constexpr int N=100+5;
int n;
bool ck(int Fi,int x,int len) {
	__int128 s=1;
	for (int i=1;i<=len;i++) {
		s*=Fi+(i-1)*x;
		if (s>n)return false;
	}
	return true;
}
inline void solve() {
	cin>>n;
	int ans=0;
	for (int i=1;i*i*i<=n;i++) {
		for (int j=3;j<=20;j++) {
			if (!ck(i,1,j))break;
			int l=1,r=(int)sqrt(n);
			while (l<=r) {
				int mid=(l+r)/2;
				if (ck(i,mid,j))l=mid+1;
				else r=mid-1;
			}
			ans+=r;
		}
	}
	cout<<ans<<endl;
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