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
constexpr int N=5000+5;
int n,t1,t2;
struct node{int x_1,y_1,x_2,y_2;}e[N],f[N];
bitset<N>a[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		int x_1,y_1,x_2,y_2;
		cin>>x_1>>y_1>>x_2>>y_2;
		if (x_1==x_2)e[++t1]={x_1,y_1,x_2,y_2};
		else f[++t2]={x_1,y_1,x_2,y_2};
	}
	if (t1<t2) {
		for (int i=1;i<=t1;i++) {
			if (e[i].y_1>e[i].y_2)swap(e[i].y_1,e[i].y_2);
			for (int j=1;j<=t2;j++) {
				if (f[j].x_1>f[j].x_2)swap(f[j].x_1,f[j].x_2);
				if (f[j].x_1<=e[i].x_1&&e[i].x_1<=f[j].x_2&&e[i].y_1<=f[j].y_1&&f[j].y_1<=e[i].y_2)
					a[i][j]=true;
			}
		}
		int ans=0;
		for (int i=1;i<=t1;i++) {
			for (int j=i+1;j<=t1;j++) {
				bitset<N>at=a[i]&a[j];
				int sum=(int)at.count();
				ans+=sum*(sum-1)/2;
			}
		}
		cout<<ans<<endl;
	}
	else {
		for (int i=1;i<=t2;i++) {
			if (f[i].x_1>f[i].x_2)swap(f[i].x_1,f[i].x_2);
			for (int j=1;j<=t1;j++) {
				if (e[j].y_1>e[j].y_2)swap(e[j].y_1,e[j].y_2);
				if (f[i].x_1<=e[j].x_1&&e[j].x_1<=f[i].x_2&&e[j].y_1<=f[i].y_1&&f[i].y_1<=e[j].y_2)
					a[i][j]=true;
			}
		}
		int ans=0;
		for (int i=1;i<=t2;i++) {
			for (int j=i+1;j<=t2;j++) {
				bitset<N>at=a[i]&a[j];
				int sum=(int)at.count();
				ans+=sum*(sum-1)/2;
			}
		}
		cout<<ans<<endl;
	}
}
/*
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