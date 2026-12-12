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
// inline int gcd(int a,int b) {
// 	if (!b)return a;
// 	return gcd(b,a%b);
// }
void gcd(int a,int b,int &x,int &y){
	if(!b){
		x=1;
		y=0;
		return;
	}
	gcd(b,a%b,y,x);
	y-=a/b*x;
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
constexpr int N=3e5+5;
int n,a,b,c,d;
int q[N],t1;
inline void solve() {
	cin>>n>>a>>b>>c>>d;
	while (c) {
		if (a==c) {
			c=0;
			d-=b;
			break;
		}
		if (a>c) {
			swap(a,c);
			swap(b,d);
		}
		int k=c/a;
		c-=k*a;
		d-=k*b;
	}
	if (d==0) {
		cout<<add(mul(n*(n-1)/2,a),mul(b,n))<<endl;
		return;
	}
	int xt=abs(d);
	for (int i=1;i*i<=xt;i++)
		if (xt%i==0) {
			q[++t1]=i;
			if (i*i!=xt)q[++t1]=xt/i;
		}
	sort(q+1,q+t1+1);
	for (int i=t1;i>=1;i--) {
		int GCD=gcd(a,q[i]);
		if (b%GCD!=0)continue;
		int x=a/GCD,y=b/GCD,z=q[i]/GCD;
		int inv=inv_(x,z);

	}
}
/*
a_i^4-k*a_i=a_j^4-k*a_j
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}