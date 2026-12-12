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
int n,k,t,a[N],t1,tot,b[N];
struct node{int l,r;}e[N];
inline void solve() {
	cin>>n>>k>>t;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		if (a[i]<t)b[++tot]=a[i];
	}
	sort(b+1,b+tot+1);
	b[tot+1]=t;
	int l=0,r=0;
	for (int i=1;i<=tot+2;i++) {
		if (i==tot+2||b[i]>r) {
			e[++t1]={l,r};
			if (i!=tot+2) {
				l=b[i];
				r=b[i]+k;
			}
		}
		else r=b[i]+k;
	}
	int ans=0;
	for (int i=2;i<=t1;i++) {
		int len=e[i].l-e[i-1].r;
		ans+=(len-1)/k+1;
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