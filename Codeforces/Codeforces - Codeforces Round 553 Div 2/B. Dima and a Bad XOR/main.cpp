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
constexpr int N=500+5;
int n,m,a[N][N];
inline void solve() {
	cin>>n>>m;
	int id=0,s=0;
	for (int i=1;i<=n;i++) {
		bool flag=true;
		for (int j=1;j<=m;j++) {
			cin>>a[i][j];
			if (a[i][j]!=a[i][1])
				flag=false;
		}
		s^=a[i][1];
		if (!flag)id=i;
	}
	if (!id) {
		if (!s)cout<<"NIE"<<endl;
		else {
			cout<<"TAK"<<endl;
			for (int i=1;i<=n;i++)cout<<"1 ";
			cout<<endl;
		}
		return;
	}
	s^=a[id][1];
	cout<<"TAK"<<endl;
	for (int i=1;i<id;i++)cout<<"1 ";
	for (int i=1;i<=m;i++)
		if (s!=a[id][i]) {
			cout<<i<<" ";
			break;
		}
	for (int i=id+1;i<=n;i++)cout<<"1 ";
	cout<<endl;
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