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
constexpr int N=2e6+5;
string s;
int n,z[N],q[N],p[N];
void g(){
	int L=1,R=0;
	z[1]=0;
	for(int i=2;i<=n;i++){
		if(R>=i){
			int k=i-L+1;
			z[i]=min(R-i+1,z[k]);
		}
		else z[i]=0;
		while(i+z[i]<=n&&s[i+z[i]]==s[z[i]+1])z[i]++;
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
	g();
	z[1]=n;
	for (int i=n;i>=2;i--)
		if (z[i]+1==i)z[i]+=z[i+z[i]];
	for (int i=1;i<=n;i++)p[i]=z[i];
	sort(p+1,p+n+1,greater<int>());
	for (int i=1;i<=n;i++)
		if (!z[i])cout<<"0 ";
		else {
			int l=1,r=n;
			while (l<=r) {
				int mid=(l+r)/2;
				if (p[mid]>=z[i])l=mid+1;
				else r=mid-1;
			}
			cout<<r<<" ";
		}
	cout<<endl;
}
/*
dLGXoddLGXod
dLGXoddLGXod 12
LGXoddLGXod 0
GXoddLGXod 0
XoddLGXod 0
oddLGXod 0
ddLGXod 1
dLGXod 6
LGXod 0
GXod 0
Xod 0
od 0
d 1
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