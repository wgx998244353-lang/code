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
constexpr int N=1e6+5;
int n,a[N],b[N],ans,mx[N][25],mn[N][25];
int get_max(int l,int r) {
	if (r<l)return 0;
	int lg_2=(int)log2(r-l+1);
	return max(mx[l][lg_2],mx[r-(1ll<<lg_2)+1][lg_2]);
}
int get_min(int l,int r) {
	if (r<l)return 0;
	int lg_2=(int)log2(r-l+1);
	return min(mn[l][lg_2],mn[r-(1ll<<lg_2)+1][lg_2]);
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		b[i]=b[i-1]+a[i];
		mx[i][0]=mn[i][0]=b[i];
	}
	for (int j=1;j<=20;j++)
		for (int i=1;i+(1ll<<j)-1<=n;i++) {
			mx[i][j]=max(mx[i][j-1],mx[i+(1ll<<(j-1))][j-1]);
			mn[i][j]=min(mn[i][j-1],mn[i+(1ll<<(j-1))][j-1]);
		}
	ans=max(0ll,get_max(1,n))-min(0ll,get_min(1,n))+1;
	for (int i=1;i<=n;i++) {
		ans=max(ans,max(0ll,max(get_max(1,i-1),get_max(i,n)-a[i]*2))-min(0ll,min(get_min(1,i-1),get_min(i,n)-a[i]*2))+1);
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