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
int n,k,a[N],q[N],p[N],mx[N][21],mn[N][21],log_2[N];
int ans_mn(int l,int r) {
	int lg=log_2[r-l+1];
	return min(mn[l][lg],mn[r-(1ll<<lg)+1][lg]);
}
int ans_mx(int l,int r) {
	int lg=log_2[r-l+1];
	return max(mx[l][lg],mx[r-(1ll<<lg)+1][lg]);
}
inline void solve() {
	cin>>n>>k;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		mx[i][0]=mn[i][0]=a[i];
		if (i!=1)log_2[i]=log_2[i/2]+1;
	}
	for (int j=1;j<=20;j++)
		for (int i=1;i+(1ll<<j)-1<=n;i++) {
			mx[i][j]=max(mx[i][j-1],mx[i+(1ll<<(j-1))][j-1]);
			mn[i][j]=min(mn[i][j-1],mn[i+(1ll<<(j-1))][j-1]);
		}
	a[0]=-1e18;
	q[0]=1;
	for (int i=1;i<=n;i++) {
		if (a[i-1]>a[i])q[i]=0;
		else q[i]=1;
		q[i]&=q[i-1];
	}
	a[n+1]=1e18;
	p[n+1]=1;
	for (int i=n;i>=1;i--) {
		if (a[i]>a[i+1])p[i]=0;
		else p[i]=1;
		p[i]&=p[i+1];
	}
	for (int i=1;i<=n;i++) {
		if (!(q[i-1]&&p[i+k]))continue;
		int mn_=ans_mn(i,i+k-1),mx_=ans_mx(i,i+k-1);
		if (a[i-1]<=mn_&&mx_<=a[i+k]) {
			cout<<"Yes"<<endl;
			return;
		}
	}
	cout<<"No"<<endl;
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