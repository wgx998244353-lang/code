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
constexpr int N=10+5,M=3e5+5;
int n,k,a[N],t1;
struct edge{int b[N];}e[M];
bool cmp(edge e,edge f) {
	for (int i=1;i<=n;i++)
		if (e.b[i]!=f.b[i])
			return e.b[i]<f.b[i];
	return false;
}
void dfs(int x,int s) {
	if (x==1) {
		a[1]=s;
		t1++;
		for (int i=1;i<=n;i++)e[t1].b[i]=a[i];
		return;
	}
	for (int i=0;i*x<=s;i++) {
		a[x]=i;
		dfs(x-1,s-i*x);
	}
}
inline void solve() {
	cin>>n>>k;
	dfs(n,k);
	sort(e+1,e+t1+1,cmp);
	for (int i=1;i<=t1;i++) {
		for (int j=1;j<=n;j++)cout<<e[i].b[j]<<" ";
		cout<<endl;
	}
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