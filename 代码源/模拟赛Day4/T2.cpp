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
constexpr int N=105;
int n,l[N],h[N],op[N],f[N][N],q[N],p[N];
inline void solve() {
	n=read();
	for (int i=1;i<=n;i++) {
		l[i]=read();
		h[i]=read();
		op[i]=read();
	}
	for (int i=1;i<=n;i++) {
		for (int j=1;j<=h[i];j++) {
			f[i][j]=0;
		}
	}
	for (int i=1;i<=h[1];i++){f[0][i]=1;}
	l[0]=0;h[0]=h[1];
	for (int i=1;i<=n;i++) {
		for (int j=1;j<=min(h[i],h[i-1]);j++) {
			if (op[i]==0) {
				int d=1;
				for (int k=j;k>=1;k--) {
					// cout<<j-k+l[i]-1<<" "<<j-k<<" "<<mul(d,p[j-k])<<endl;
					f[i][k]=add(f[i][k],mul(f[i-1][j],mul(d,p[j-k])));
					if (l[i]!=0||j-k!=0)d=mul(d,add(l[i],j-k));
				}
			}
			else {
				int d=1;
				for (int k=j;k<=h[i];k++) {
					// if (k==3)cout<<f[i-1][j]<<" "<<mul(d,p[k-j])<<endl;
					// cout<<k-j+l[i]-1<<" "<<k-j<<" "<<mul(d,p[k-j])<<endl;
					// cout<<d<<" "<<p[k-j]<<endl;
					f[i][k]=add(f[i][k],mul(f[i-1][j],mul(d,p[k-j])));
					if (l[i]!=0||k-j!=0)d=mul(d,add(l[i],k-j));
				}
			}
		}
	}
	// for (int i=1;i<=n;i++)
	// 	for (int j=1;j<=h[i];j++)
	// 		cout<<i<<" "<<j<<" "<<f[i][j]<<endl;
	int ans=0;
	for (int i=1;i<=h[n];i++)ans=add(ans,f[n][i]);
	write(ans);
	putchar('\n');
}
/*
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	q[0]=p[0]=1;
	for (int i=1;i<=N-1;i++) {
		q[i]=mul(q[i-1],i);
		p[i]=qpow(q[i],mod-2);
	}
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}