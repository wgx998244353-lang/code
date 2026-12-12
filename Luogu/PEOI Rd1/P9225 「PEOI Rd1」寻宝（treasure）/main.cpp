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
constexpr int N=2e3+5,M=(1ll<<12)+5;
int n,a[N],b[N],d[M*2],t1;
int f[M];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<=n;i++)cin>>b[i];
	for (int i=0;i<4096;i++)f[i]=1e18;
	f[0]=0;
	for (int i=1;i<n;i++) {
		t1=0;
		for(int j=1;j<4096;j++)
			if(f[j]<(int)1e18) {
				if (t1==8192)break;
				d[++t1]=f[j]-f[j-1];
			}
		int dt=1;
		while (1){
			if (t1==8192)break;
			if (a[i]+b[i]*(dt-1)>a[n])break;
			d[++t1]=a[i]+b[i]*(dt-1);
			dt++;
		}
		sort(d+1,d+t1+1);
		for (int j=1;j<4096;j++)f[j]=1e18;
		for (int j=1;j<=t1;j++) {
			d[j]+=d[j-1];
			if (d[j]>=a[n])break;
			f[j/2]=min(f[j/2],d[j]);
		}
	}
	int ans=a[n];
	for (int i=1;i<4096;i++)ans=min(ans,f[i]);
	cout<<ans<<endl;
}
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}