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
constexpr int N=21;
int l,r,sum,g[N],dp[N][N][N][N][4],f[N][N][N][4];
inline int ans(int x) {
	sum=0;
	int xt=x;
	while (xt) {
		g[++sum]=xt%10;
		xt/=10;
	}
	int ans_=0;
	for (int id_mx=0;id_mx<=9;id_mx++) {
		for (int i=0;i<=sum+1;i++)
			for (int j=0;j<=sum+1;j++)
				for (int k=0;k<=sum+1;k++)
					for (int op=0;op<4;op++)
						f[i][j][k][op]=0;
		f[sum+1][0][0][0]=1;
		for (int i=sum;i>=1;i--)
			for (int sum=0;sum<=(sum-i);sum++) {
				for (int sum_mx=0;sum_mx<=sum;sum_mx++) {
					for (int j=0;j<4;j++) {
						// if (sum_mx_1==0&&sum_mx_2==0&&i==t1&&j==0)cout<<"Yes"<<endl;
						if(!f[i+1][sum_mx][sum][j])continue;
						for (int k=0;k<=((j==1||j==3)?9:g[i]);k++) {
							int j_=0,sum_mx_=sum_mx,sum_=sum;
							if (j<=1) {
								if (k!=0) {
									if (j==1||k!=((j==1||j==3)?9:g[i]))j_=3;
									else j_=2;
									if (k==id_mx)sum_mx_++;
									sum_++;
								}
								else {
									if (j==1||k!=((j==1||j==3)?9:g[i]))j_=1;
									else j_=0;
								}
							}
							else {
								if (j==3||k!=((j==1||j==3)?9:g[i]))j_=3;
								else j_=2;
								if (k==id_mx)sum_mx_++;
									sum_++;
							}
							f[i][sum_mx_][sum_][j_]+=f[i+1][sum_mx][sum][j];
						}
					}
				}
			}
		for (int sum=0;sum<=sum;sum++) {
			for (int sum_mx=0;sum_mx<=sum;sum_mx++) {
				if (sum_mx*2<sum)continue;
				for (int op=2;op<4;op++)
					ans_+=f[1][sum_mx][sum][op];
			}
		}
	}
	// cout<<ans_<<endl;
	for (int id_mx_1=0;id_mx_1<=9;id_mx_1++) {
		for (int id_mx_2=id_mx_1+1;id_mx_2<=9;id_mx_2++) {
			for (int i=0;i<=sum+1;i++)
				for (int j=0;j<=sum+1;j++)
					for (int k=0;k<=sum+1;k++)
						for (int sum=0;sum<=sum+1;sum++)
							for (int op=0;op<4;op++)
								dp[i][j][k][sum][op]=0;
			dp[sum+1][0][0][0][0]=1;
			for (int i=sum;i>=1;i--)
				for (int sum=0;sum<=(sum-i);sum++) {
					for (int sum_mx_1=0;sum_mx_1<=sum;sum_mx_1++) {
						for (int sum_mx_2=0;sum_mx_2+sum_mx_1<=sum;sum_mx_2++) {
							for (int j=0;j<4;j++) {
								// if (sum_mx_1==0&&sum_mx_2==0&&i==t1&&j==0)cout<<"Yes"<<endl;
								for (int k=0;k<=((j==1||j==3)?9:g[i]);k++) {
									int j_=0,sum_mx_1_=sum_mx_1,sum_mx_2_=sum_mx_2,sum_=sum;
									if (j<=1) {
										if (k!=0) {
											if (j==1||k!=((j==1||j==3)?9:g[i]))j_=3;
											else j_=2;
											if (k==id_mx_1)sum_mx_1_++;
											if (k==id_mx_2)sum_mx_2_++;
											sum_++;
										}
										else {
											if (j==1||k!=((j==1||j==3)?9:g[i]))j_=1;
											else j_=0;
										}
									}
									else {
										if (j==3||k!=((j==1||j==3)?9:g[i]))j_=3;
										else j_=2;
										if (k==id_mx_1)sum_mx_1_++;
										if (k==id_mx_2)sum_mx_2_++;
											sum_++;
									}
									dp[i][sum_mx_1_][sum_mx_2_][sum_][j_]+=dp[i+1][sum_mx_1][sum_mx_2][sum][j];
								}
							}
						}
					}
				}
			for (int sum=0;sum<=sum;sum++) {
				for (int sum_mx_1=0;sum_mx_1<=sum;sum_mx_1++) {
					for (int sum_mx_2=0;sum_mx_2+sum_mx_1<=sum;sum_mx_2++) {
						if (sum_mx_1*2<sum)continue;
						if (sum_mx_1==sum_mx_2)
							for (int op=2;op<4;op++)
								ans_-=dp[1][sum_mx_1][sum_mx_2][sum][op];
					}
				}
			}
		}
	}
	return ans_;
}
inline void solve() {
	l=read(),r=read();
	cout<<ans(r)-ans(l-1)<<endl;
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