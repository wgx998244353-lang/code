#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
inline int read()
{
	int x=0,f=1;
	char ch=(char)getchar();
	while(ch<'0'||ch>'9')
	{
		if(ch=='-')
			f=-1;
		ch=(char)getchar();
	}
	while(ch>='0' && ch<='9')
		x=x*10+ch-'0',ch=(char)getchar();
	return x*f;
}
void write(int x)
{
	if(x<0)
		putchar('-'),x=-x;
	if(x>9)
		write(x/10);
	putchar((char)(x%10+'0'));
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
int n,p,q,a[N],b[N];
bool ck(int x) {
	if (x==0)return true;
	for (int i=1;i<=n;i++) {b[i]=a[i];}
	sort(b+1,b+x+1,greater<>());
	int p_=p,q_=q;
	for (int i=1;i<=x;i++) {
		if (26-b[i]<=p_)p_-=26-b[i];
		else if (b[i]<=q_)q_-=b[i];
		else {return false;};
	}
	return true;
}
inline void solve() {
	n=read();p=read();q=read();
	for (int i=1;i<=n;i++) {
		char c;
		cin>>c;
		a[i]=c-'a';
	}
	int l=0,r=n;
	while (l<=r) {
		int mid=(l+r)/2;
		if (ck(mid))l=mid+1;
		else r=mid-1;
	}
	sort(a+1,a+r+1,greater<>());
	for (int i=1;i<=r;i++) {
		if (26-a[i]<=p)p-=26-a[i];
		else q-=a[i];
		a[i]=0;
	}
	if (r!=n)a[r+1]-=q;
	for (int i=r+2;i<=n;i++) {
		if (26-a[i]<=p) {
			p-=26-a[i];
			a[i]=0;
		}
	}
	for (int i=1;i<=n;i++) {cout<<char('a'+a[i]);}
	cout<<endl;
}
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}