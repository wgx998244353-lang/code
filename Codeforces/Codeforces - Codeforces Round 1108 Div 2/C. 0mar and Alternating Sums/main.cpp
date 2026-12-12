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
constexpr int N=2e5+5;
int n,a[N],t1,f[N][3],fac[N],inv[N];
struct edge{int val,sum;}e[N];
int C(int n,int m) {
	if (n<0||m<0||m>n)return 0;
	return mul(mul(fac[n],inv[n-m]),inv[m]);
}
inline void solve() {
	t1=0;
	cin>>n;
	fac[0]=inv[0]=1;
	for (int i=1;i<=n;i++) {
		fac[i]=mul(fac[i-1],i);
		inv[i]=qpow(fac[i],mod-2);
	}
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<=n;i++) {
		int qt=i;
		while (qt<n&&a[qt+1]==a[i])qt++;
		int len=qt-i+1;
		e[++t1]={a[i],len};
		i=qt;
	}
	for (int i=0;i<=t1;i++)f[i][0]=f[i][1]=f[i][2]=0;
	f[0][0]=1;
	for (int i=1;i<=t1;i++) {
		if (e[i].val==-1) {
			for (int j=0;j<=e[i].sum;j++) {
				if (j%2==0)f[i][0]=add(f[i][0],C(e[i].sum,j));
				else f[i][1]=add(f[i][1],C(e[i].sum,j));
			}
		}
		else {
			for (int j=0;j<=e[i].sum;j+=2)
				for (int op=0;op<3;op++)
					f[i][op]=add(f[i][op],mul(f[i-1][op],C(e[i].sum,j)));
			if (i!=1&&e[i].val==e[i-1].val+1) {
				int ans=0;
				for (int j=1;j<=e[i-1].sum;j+=2)
					ans=add(ans,mul(f[i-2][1],C(e[i-1].sum,j)));
				for (int j=1;j<=e[i].sum;j+=2)
					f[i][2]=add(f[i][2],mul(ans,C(e[i].sum,j)));
			}
		}
	}
	cout<<add(f[t1][0],f[t1][2])<<endl;
}
/*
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