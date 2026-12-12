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
constexpr int N=1e6+5;
int a[11][11],f[4][2]={{1,0},{-1,0},{0,1},{0,-1}};
inline void solve() {
	for (int i=1;i<=2;i++)
		for (int j=1;j<=2;j++) {
			char c;
			cin>>c;
			a[i][j]=c-'A';
		}
	int x=0,y=0;
	for (int i=1;i<=2;i++)
		for (int j=1;j<=2;j++)
			if (!a[i][j]) {
				x=i;
				y=j;
				break;
			}
	bool flag=false;
	for (int i=0;i<4;i++) {
		int xx=x+f[i][0],yy=y+f[i][1];
		if (xx<1||yy<1||xx>2||yy>2)continue;
		if (a[xx][yy]==3) {
			flag=true;
			break;
		}
	}
	if (flag)cout<<"Yes"<<endl;
	else cout<<"No"<<endl;
}
/*
a[i]<l
r<a[i+1]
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