#include<bits/stdc++.h>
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
constexpr int N=2e6+5;
int n,len;
vector<int>a[N],d,f[N];
vector<pii>id[N];
inline void solve() {
	cin>>n>>len;
	d.resize(len+5);
	for (int i=1;i<=len;i++) {
		char c;
		cin>>c;
		d[i]=c-'0';
	}
	for (int i=1;i<=len/2;i++)swap(d[i],d[len-i+1]);
	for (int i=1;i<=n;i++) {
		a[i].resize(len+5);
		for (int j=1;j<=len;j++) {
			char c;
			cin>>c;
			a[i][j]=c-'0';
		}
		for (int j=1;j<=len/2;j++)swap(a[i][j],a[i][len-j+1]);
	}
	f[0].assign(n*2+5,0);
	id[0].assign(n*2+5,{0,0});
	f[0][0]=1;
	for (int i=1;i<=len;i++) {
		f[i].assign(n*2+5,0);
		id[i].assign(n*2+5,{0,0});
		int sum_0=0,sum_1=0;
		for (int j=1;j<=n;j++)
			if (a[j][i])sum_1++;
			else sum_0++;
		int sum=0;
		if (d[i])sum=1;
		for (int j=0;j<=n*2;j++) {
			if (j%2==0&&j/2-sum+sum_0>=0&&f[i-1][j]) {
				f[i][j/2-sum+sum_0]=1;
				id[i][j/2-sum+sum_0]={j,1};
			}
			if (j%2==0&&j/2-sum+sum_1>=0&&f[i-1][j]) {
				f[i][j/2-sum+sum_1]=1;
				id[i][j/2-sum+sum_1]={j,0};
			}
		}
	}
	if (!f[len][0])cout<<-1<<endl;
	else {
		int at=0;
		for (int i=len;i>=1;i--) {
			cout<<id[i][at].second;
			at=id[i][at].first;
		}
		cout<<endl;
	}
}
/*
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}