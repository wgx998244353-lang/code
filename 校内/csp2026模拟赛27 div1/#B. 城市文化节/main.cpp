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
constexpr int N=300+5;
int n,l[N],r[N],a[N*2][N*2],b[N*2][N*2],f[N*2][N*2],t1;
struct edge{int s,id,op;}e[N*2];
bool cmp(edge e,edge f){return e.s<f.s;}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		int L,R;
		cin>>L>>R;
		e[++t1]={L,i,0};
		e[++t1]={R,i,1};
	}
	sort(e+1,e+t1+1,cmp);
	e[0].s=-1e18;
	int gt=0;
	for (int i=1;i<=t1;i++) {
		int ht=gt;
		if (e[i].s!=e[i-1].s)ht++;
		if (e[i].op==0)l[e[i].id]=ht;
		else r[e[i].id]=ht;
		gt=ht;
	}
	for (int i=1;i<=n;i++)
		for (int j=1;j<=l[i];j++)
			a[j][r[i]]++;
	for (int i=1;i<=gt;i++)
		for (int j=i+1;j<=gt;j++)
			b[i][j]=b[i][j-1]+a[i][j];
	for (int i=2;i<=gt;i++)
		for (int L=1;L+i-1<=gt;L++) {
			int R=L+i-1;
			for (int k=L;k<R;k++)
				f[L][R]=max(f[L][R],f[L][k]+f[k+1][R]+(b[L][R]>b[L][k]+b[k+1][R]));
		}
	cout<<f[1][gt]<<endl;
}
/*
*/
signed main() {
	freopen("b.in","r",stdin);
	freopen("b.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}