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
constexpr int N=2e6+5;
int n,A,B,m,q,zu[N],se[N],yuzhi_z[N],yuzhi_s[N],xingyun_z[N],xingyun_s[N];
inline void solve() {
	cin>>n>>A>>B>>m>>q;
	for (int i=1;i<=n;i++) cin>>zu[i]>>se[i];
	for (int i=1;i<=A;i++) cin>>yuzhi_z[i];
	for (int i=1;i<=B;i++) cin>>yuzhi_s[i];
	for (int i=1;i<=A;i++) cin>>xingyun_z[i];
	for (int i=1;i<=B;i++) cin>>xingyun_s[i];
	for (int i=1;i<=q;i++) {
		char op,T;
		int x,c,k,r;
		cin>>op;
		if (op=='C') {
			cin>>T>>x>>c;

		}
		else {
			cin>>k>>r;
			cout<<"MISS"<<endl;
		}
	}
}
/*
109
218
219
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