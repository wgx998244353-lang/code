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
int n,c[N],sum_A[N],sum_B[N];
struct edge{int a,b,id;}e[N];
bool cmp(edge e,edge f){return e.a<f.a;}
bool cp1(edge e,edge f){return e.b<f.b;}
int lowbit(int x){return x&-x;}
void modify(int x,int s) {
	while (x<=n) {
		c[x]+=s;
		x+=lowbit(x);
	}
}
int query(int x) {
	int s=0;
	while (x) {
		s+=c[x];
		x-=lowbit(x);
	}
	return s;
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)e[i].id=i;
	for (int i=1;i<=n;i++)cin>>e[i].a;
	for (int i=1;i<=n;i++)cin>>e[i].b;
	int ans=0;
	sort(e+1,e+n+1,cmp);
	for (int i=1;i<=n;i++)sum_A[e[i].id]=e[i].a-i;
	sort(e+1,e+n+1,cp1);
	for (int i=1;i<=n;i++)sum_B[e[i].id]=e[i].b-i;
	for (int i=1;i<=n;i++)ans+=abs(sum_A[i]-sum_B[i]);
	sort(e+1,e+n+1,cp1);
	int g=-1e18,h=0;
	for (int i=1;i<=n;i++) {
		if (e[i].b!=g)h++;
		g=e[i].b;
		e[i].b=h;
	}
	sort(e+1,e+n+1,cmp);
	for (int i=1;i<=n;i++) {
		ans+=query(n)-query(e[i].b);
		modify(e[i].b,1);
	}
	cout<<ans<<endl;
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