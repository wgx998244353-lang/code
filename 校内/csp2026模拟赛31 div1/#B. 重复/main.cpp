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
constexpr int N=5000+5;
int n,m,a[N*2],b[N*2],d[N*2],z[N*2],c[N*2],t1;
vector<int>e[N*2];
string s;
void g(){
	t1=0;
	for (int i=1;i<=m;i++)d[++t1]=b[i];
	d[++t1]=10;
	for (int i=1;i<=n;i++)d[++t1]=a[i];
	int L=1,R=0;
	z[1]=0;
	for(int i=2;i<=n+m+1;i++){
		if(R>=i){
			int k=i-L+1;
			z[i]=min(R-i+1,z[k]);
		}
		else z[i]=0;
		while(i+z[i]<=n+m+1&&d[i+z[i]]==d[z[i]+1])z[i]++;
		if(i+z[i]-1>R){
			R=i+z[i]-1;
			L=i;
		}
	}
}
inline void solve() {
	cin>>s;
	n=(int)s.size();
	s=" "+s;
	for (int i=1;i<=n;i++)a[i]=s[i]-'0';
	int ans=0;
	for (int i=1;i<=n;i++) {
		m=0;
		for (int j=i;j<=n;j++)b[++m]=a[j];
		g();
		for(int j=m+2;j<=n+m+1;j++) {
			c[j-m-1]=z[j];
			if (z[j])e[z[j]].push_back(j-m-1);
		}
		int at=0,bt=0;
		for (int j=i+2;j<=n;j++)
			if (c[j])bt++;
		for (int j=1;i+j-1<=n;j++) {
			if (i+j+1<=n&&c[i+j+1]>=j)bt--;
			for (int q=0;q<(int)e[j].size();q++)
				if (e[j][q]>i+j+1)bt--;
			e[j].clear();
			if (i-j>=1&&(i-j)+c[i-j]>=i)at++;
			ans+=at*bt;
		}
	}
	cout<<ans<<endl;
}
/*
*/
signed main() {
	freopen("c.in","r",stdin);
	freopen("c.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}