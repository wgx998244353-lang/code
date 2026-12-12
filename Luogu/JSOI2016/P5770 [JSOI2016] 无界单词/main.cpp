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
constexpr int N=64+5;
int n,kt,a[N],nxt[N],cnt[N];
__int128 f[N],d[N],g[N];
inline void solve() {
	cin>>n>>kt;
	if (kt>f[n]/2) {
		a[1]=1;
		kt-=f[n]/2;
	}
	else a[1]=0;
	nxt[1]=0;g[1]=1;
	memset(cnt,0,sizeof(cnt));
	for (int i=2;i<=n;i++) {
		a[i]=0;
		int nj=0;
		for(int ni=2;ni<=i;ni++){
			while(nj>0&&a[nj+1]!=a[ni])nj=nxt[nj];
			if(a[nj+1]==a[ni])nj++;
			nxt[ni]=nj;
			if (nj)g[ni]=0;
			else g[ni]=1;
		}
		while (nj) {
			cnt[nj]=i;
			nj=nxt[nj];
		}
		for (int j=i+1;j<=n;j++) {
			g[j]=d[j-i];
			for (int k=1;k*2<=j;k++) {
				if (k>=i)g[j]-=g[k]*d[j-k*2];
				else if (k<=j-i)g[j]-=g[k]*d[j-i-k];
				else if(cnt[k-j+i]==i)g[j]-=g[k];
			}
		}
		if (g[n]<kt) {
			a[i]=1;
			kt-=g[n];
		}
	}
	cout<<(unsigned int)f[n]<<endl;
	for (int i=1;i<=n;i++)cout<<char(a[i]+'a');
	cout<<endl;
}
/*
12121
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	d[0]=1;
	for (int i=1;i<=64;i++)d[i]=d[i-1]*2;
	for (int i=1;i<=64;i++) {
		f[i]=d[i];
		for (int j=1;j*2<=i;j++)
			f[i]-=f[j]*d[i-j*2];
	}
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}