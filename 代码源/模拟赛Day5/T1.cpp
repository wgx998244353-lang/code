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
constexpr int N=1e4+5,M=5e5+5;
int n,a[N],g[N],t1;
struct edge{int l,r;}e[M];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		g[a[i]]=i;
	}
	for (int i=1;i<=n;i++) {
		if (i==a[i])continue;
		while (g[i]-i>n-g[i]+1) {
			int dt=g[i];
			e[++t1]={dt-(n-dt+1),n};
			for (int j=dt;j<=n;j++) {
				swap(a[j-(n-dt+1)],a[j]);
				g[a[j-(n-dt+1)]]=j-(n-dt+1);
				g[a[j]]=j;
			}
		}
		//23451
		int dt=g[i];
		e[++t1]={i,dt+(dt-i)-1};
		for (int j=i;j<=dt-1;j++) {
			swap(a[j],a[dt+(j-i)]);
			g[a[j]]=j;
			g[a[dt+(j-i)]]=dt+(j-i);
		}
	}
	cout<<t1<<endl;
	for (int i=1;i<=t1;i++)cout<<e[i].l<<" "<<e[i].r<<endl;
}
/*
*/
signed main() {
	freopen("Apocalypse.in","r",stdin);
	freopen("Apocalypse.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}