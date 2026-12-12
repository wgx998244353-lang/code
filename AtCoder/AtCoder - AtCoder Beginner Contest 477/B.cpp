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
int n,D,tot,d[N];
struct edge{int s,id;}e[N];
bool cmp(edge e,edge f){return e.s<f.s;}
inline void solve() {
	cin>>n>>D;
	for (int i=1;i<=n;i++) {
		cin>>e[i].s;
		e[i].id=i;
	}
	sort(e+1,e+n+1,cmp);
	for (int i=1;i<=n;i++) {
		int flag=1;
		if (i!=1&&e[i].s-e[i-1].s<D)flag=0;
		if (i!=n&&e[i+1].s-e[i].s<D)flag=0;
		if (flag)d[++tot]=e[i].id;
	}
	sort(d+1,d+tot+1);
	cout<<tot<<endl;
	for (int i=1;i<=tot;i++)cout<<d[i]<<" ";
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