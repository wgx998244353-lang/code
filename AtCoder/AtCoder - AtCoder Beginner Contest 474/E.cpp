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
int n,vis[N];
struct edge{int a,b,c,id;}e[N];
bool cmp(edge e,edge f){return e.a<f.a;}
bool cp1(edge e,edge f){return e.c<f.c;}
inline void solve() {
	for (int i=1;i<=n;i++)vis[i]=0;
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>e[i].a>>e[i].b;
		e[i].c=e[i].a-e[i].b;
		e[i].id=i;
	}
	sort(e+1,e+n+1,cmp);
	int id_=e[1].id,a_=e[1].a,b_=e[1].b;
	sort(e+1,e+n+1,cp1);
	int ans=0,mn=1e18,qt=0;
	for (int i=1;i<=n;i++)
		if (e[i].id!=id_)qt+=e[i].b;
	for (int i=1;i<=n;i++) {
		if (e[i].id!=id_)qt-=e[i].b;
		ans+=e[i].a;
		vis[e[i].id]=1;
		if (!vis[id_]) {
			if (i>=n-i)mn=min(mn,ans+qt+b_);
			else mn=min(mn,ans+(n-i*2)*a_+qt);
		}
		else mn=min(mn,ans+max(n-i*2,0ll)*a_+qt);
	}
	cout<<mn<<endl;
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
	T=read();
	while (T--){solve();}
	return 0;
}