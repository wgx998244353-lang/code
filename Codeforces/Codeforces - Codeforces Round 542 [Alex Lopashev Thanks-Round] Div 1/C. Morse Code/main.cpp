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
constexpr int N=3000+5;
int n,a[N],dp[N],ans,t1,tree[N*N][2];
//垃圾题意毁我青春
bool chk(int l,int r) {
	int sum=0;
	for (int i=l;i<=r;i++)sum=sum*2+a[i];
	if (sum==3||sum==5||sum==14||sum==15)return false;
	return true;
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<=n;i++) {
		int p=0;
		dp[i+1]=1;
		for (int j=i;j>=1;j--) {
			dp[j]=0;
			for (int k=1;j+k<=i+1&&k<=4;k++)
				if (k!=4||(k==4&&chk(j,j+k-1)))dp[j]=add(dp[j],dp[j+k]);
			if (!tree[p][a[j]]) {
				tree[p][a[j]]=++t1;
				ans=add(ans,dp[j]);
			}
			p=tree[p][a[j]];
		}
		cout<<ans<<endl;
	}
}
/*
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