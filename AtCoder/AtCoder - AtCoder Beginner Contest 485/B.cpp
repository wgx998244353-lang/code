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
constexpr int N=100+5;
int n,m,op[N][N];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++) {
			char c;
			cin>>c;
			if (c=='o')op[i][j]=1;
			else op[i][j]=0;
		}
	for (int i=1;i<=n;i++) {
		bool flag=true;
		for (int j=1;j<=m;j++)
			if (op[i][j]) {
				flag=false;
				break;
			}
		if (flag) {
			cout<<"Faucet "<<i<<endl;
			return;
		}
	}
	for (int i=1;i<=m;i++) {
		bool flag=true;
		for (int j=1;j<=n;j++)
			if (op[j][i]) {
				flag=false;
				break;
			}
		if (flag) {
			cout<<"Drain "<<i<<endl;
			return;
		}
	}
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