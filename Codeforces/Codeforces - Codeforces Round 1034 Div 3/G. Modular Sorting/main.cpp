#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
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
constexpr int N=5e5+5,M=2e3+5;
int n,m,q,a[N],t1,b[N],c[N],sum[M];
inline void solve() {
	t1=0;
	cin>>n>>m>>q;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i*i<=m;i++)
		if (m%i==0) {
			b[++t1]=i;
			c[i]=t1;
			if (i*i!=m) {
				b[++t1]=m/i;
				c[m/i]=t1;
			}
		}
	for (int i=1;i<=t1;i++) {
		sum[i]=0;
		for (int j=2;j<=n;j++)
			if ((a[j-1]%b[i])>(a[j]%b[i]))sum[i]++;
	}
	while (q--){
		int op,x,s;
		cin>>op>>x;
		if (op==1) {
			cin>>s;
			for (int i=1;i<=t1;i++) {
				if (x!=1&&(a[x-1]%b[i])>(a[x]%b[i]))sum[i]--;
				if (x!=n&&(a[x]%b[i])>(a[x+1]%b[i]))sum[i]--;
			}
			a[x]=s;
			for (int i=1;i<=t1;i++) {
				if (x!=1&&(a[x-1]%b[i])>(a[x]%b[i]))sum[i]++;
				if (x!=n&&(a[x]%b[i])>(a[x+1]%b[i]))sum[i]++;
			}
		}
		else {
			int GCD=gcd(x,m);
			if (sum[c[GCD]]>=m/GCD)cout<<"NO"<<endl;
			else cout<<"YES"<<endl;
		}
	}
}
/*
4 5 2 2 4 1 0
0 1 0 0 0 1 0
4 5 2 5 4 1 0
0 1 0 1 0 1 0
0 1 2 3 4 5 6
2
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}