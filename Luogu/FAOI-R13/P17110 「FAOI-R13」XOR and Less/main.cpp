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
constexpr int N=1e6+5,Max=(1ll<<31)-1;
int n,a[N],nxt[N][31],b[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {cin>>a[i];}
	for (int i=0;i<=30;i++) {b[i]=n+1;}
	for (int i=n;i>=1;i--)
		for (int j=0;j<=30;j++) {
			nxt[i][j]=b[j];
			if (a[i]&(1ll<<j)) {b[j]=i;}
		}
	int ans=0;
	for (int i=1;i<=n;i++) {
		int s=a[i],r=i;
		while (r<=n) {
			if (s==Max) {
				ans=add(ans,mul((n-r+1),s));
				break;
			}
			int mn=1e18;
			bool flag=false;
			for (int j=0;j<=30;j++) {
				if (!(s&(1ll<<j))) {
					mn=min(mn,nxt[r][j]);
					flag=true;
				}
				else if (flag) {mn=min(mn,nxt[r][j]);}
			}
			ans=add(ans,mul((mn-r),s));
			for (int j=30;j>=0;j--) {
				int id=r;
				while (nxt[id][j]<=mn) {
					if (!(s&(1ll<<j)))s|=(1ll<<j);
					else {
						for (int k=0;k<j;k++)s|=(1ll<<k);
						break;
					}
					id=nxt[id][j];
				}
			}
			r=mn;
		}
	}
	cout<<ans<<endl;
}
/*
a[i]<l
r<a[i+1]
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}