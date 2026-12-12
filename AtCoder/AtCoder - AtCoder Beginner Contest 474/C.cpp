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
constexpr int N=2e5+5;
int n,q,a[N];
struct edge{int l,r;}e[N];
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<=n;i++)cin>>a[i];
	a[0]=0;
	a[n+1]=n+1;
	e[0].r=a[1];
	e[n+1].l=a[n];
	for (int i=1;i<=n;i++) {
		e[a[i]].l=a[i-1];
		e[a[i]].r=a[i+1];
	}
	for (int i=1;i<=q;i++) {
		int x;
		cin>>x;
		int lt=e[x].l,rt=e[x].r;
		e[lt].r=rt;
		e[rt].l=lt;
		int end=e[n+1].l;
		e[end].r=x;
		e[x].l=end;
		e[x].r=n+1;
		e[n+1].l=x;
	}
	int id=0;
	for (int i=1;i<=n;i++) {
		id=e[id].r;
		cout<<id<<" ";
	}
	cout<<endl;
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