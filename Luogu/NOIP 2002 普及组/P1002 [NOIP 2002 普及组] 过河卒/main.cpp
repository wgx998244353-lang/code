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
constexpr int N=2000+5;
int xq,yq,xp,yp,dp[N][N];
int f[8][2]={{2,1},{-2,1},{2,-1},{-2,-1},{1,2},{-1,2},{1,-2},{-1,-2}};
bool ck(int x,int y) {
	if (x<0||y<0)return false;
	if (x==xp&&y==yp)return false;
	for (int i=0;i<8;i++) {
		int xx=xp+f[i][0],yy=yp+f[i][1];
		if (x==xx&&y==yy)return false;
	}
	return true;
}
inline void solve() {
	cin>>xq>>yq>>xp>>yp;
	dp[0][0]=1;
	for (int i=0;i<=20;i++)
		for (int j=0;j<=20;j++) {
			if (ck(i-1,j))dp[i][j]+=dp[i-1][j];
			if (ck(i,j-1))dp[i][j]+=dp[i][j-1];
		}
	cout<<dp[xq][yq]<<endl;
}
/*
a[i]<l
r<a[i+1]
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