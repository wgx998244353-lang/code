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
constexpr int N=1e5+5;
int n,q,a[N],b[N],c[N];
struct node{int l,r;}e[N];
int ans(int x) {
	if (x==0)return 0;
	int L=1,R=n;
	while (L<=R) {
		int mid=(L+R)/2;
		if (e[mid].l<=x)L=mid+1;
		else R=mid-1;
	}
	return c[R-1]+b[x-e[R].l+1];
}
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		b[i]=b[i-1]+a[i];
		c[i]=c[i-1]+b[i];
		e[i].l=e[i-1].r+1;
		e[i].r=e[i].l+i-1;
	}
	for (int i=1;i<=q;i++) {
		int l,r;
		cin>>l>>r;
		cout<<ans(r)-ans(l-1)<<endl;
	}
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