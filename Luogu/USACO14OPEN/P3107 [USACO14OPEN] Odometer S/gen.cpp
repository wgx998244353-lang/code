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
		mul(a,a);
		b>>=1;
	}
	return s;
}
constexpr int N=21;
int l,r,h[10];
inline int ans(int x) {
	int ans_=0;
	for (int i=1;i<=x;i++) {
		int g=i,mx=0,dt=0;
		while (g) {
			h[g%10]++;
			g/=10;
			dt++;
		}
		for (int j=0;j<=9;j++)mx=max(mx,h[j]);
		for (int j=0;j<=9;j++)h[j]=0;
		if (mx*2>=dt)ans_++;
	}
	return ans_;
}
inline void solve() {
	int a=rand()%100+1,b=rand()%100+1;
	if (a>b)swap(a,b);
	cout<<a<<" "<<b<<endl;
}
signed main() {
	srand(time(0));
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}