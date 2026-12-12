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
constexpr int N=100+5;
int n,kt,sum,A[N],a[N],b[N],c[N],C[N][N];
struct Matrix{
	int n,m,a[N][N];
}f,dt;
inline Matrix mul_matrix(Matrix at,Matrix bt) {
	Matrix ct={};
	ct.n=at.n;ct.m=bt.m;
	for (int i=1;i<=at.n;i++)
		for (int j=1;j<=at.m;j++)
			for (int k=1;k<=bt.m;k++)
				ct.a[i][k]=add(ct.a[i][k],mul(at.a[i][j],bt.a[j][k]));
	return ct;
}
inline Matrix qpow_matrix(Matrix at,int bt) {
	Matrix s=at;
	bt--;
	while (bt) {
		if (bt&1)s=mul_matrix(s,at);
		at=mul_matrix(at,at);
		bt>>=1;
	}
	return s;
}
inline void solve() {
	cin>>n>>kt;
	for (int i=0;i<=n;i++)C[i][0]=1;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=i;j++)
			C[i][j]=add(C[i-1][j],C[i-1][j-1]);
	for (int i=1;i<=n;i++) {
		cin>>A[i];
		if (!A[i])sum++;
	}
	for (int i=0;i<=sum;i++)a[i]=add(add(C[sum][2],C[n-sum][2]),mul(sum-i,n-2*(sum-i)));
	for (int i=1;i<=sum;i++)b[i]=mul((sum-(i-1)),(sum-(i-1)));
	for (int i=1;i<=sum;i++)c[i]=mul(i,(n-sum*2+i));
	dt.n=sum+1;dt.m=sum+1;
	for (int i=1;i<=sum+1;i++)
		for (int j=1;j<=sum+1;j++)
			dt.a[i][j]=0;
	for (int i=0;i<=sum;i++)dt.a[i+1][i+1]=a[i];
	for (int i=1;i<=sum;i++)dt.a[i][i+1]=b[i];
	for (int i=1;i<=sum;i++)dt.a[i+1][i]=c[i];
	f.n=1;f.m=sum+1;
	for (int i=1;i<=sum+1;i++)f.a[1][i]=0;
	int suc=0;
	for (int i=1;i<=sum;i++)
		if (!A[i])suc++;
	f.a[1][suc+1]=1;
	Matrix ans=mul_matrix(f,qpow_matrix(dt,kt));
	cout<<mul(ans.a[1][sum+1],qpow(qpow(C[n][2],kt),mod-2))<<endl;
}
/*
f[i][j]=f[i-1][j]+(C(sum,2)+C(n-sum,2)+(sum-j)*(n-2*(sum-j)));
f[i][j+1]=f[i-1][j]+(sum-j)*(sum-j);
即:f[i][j]=f[i-1][j-1]+(sum-(j-1))^2;
f[i][j]=f[i-1][j+1]+j*(n-sum*2+j);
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