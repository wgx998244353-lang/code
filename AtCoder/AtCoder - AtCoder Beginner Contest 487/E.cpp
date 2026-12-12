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
constexpr int N=1e6+5;
int a,b,k;
inline void solve() {
	cin>>a>>b>>k;
	int len_a=1e18,len_b=1e18;
	int dt=9%a;
	for (int i=1;i<=a;i++) {
		if (dt==0) {
			len_a=i;
			break;
		}
		dt=dt*10%a;
		dt=(dt+9)%a;
	}
	dt=9%b;
	for (int i=1;i<=b;i++) {
		if (dt==0) {
			len_b=i;
			break;
		}
		dt=dt*10%b;
		dt=(dt+9)%b;
	}
	if (len_a==(int)1e18) {
		cout<<-1<<endl;
		return;
	}
	if (len_b==(int)1e18) {
		cout<<red(qpow(10,len_a*k),1)<<endl;
		return;
	}
	len_b=len_a*len_b/gcd(len_a,len_b);
	if (len_a==len_b) {
		cout<<-1<<endl;
		return;
	}
	int l=1,r=3e18;
	while (l<r) {
		int mid=(l+r)/2;
		if (mid/len_a-mid/len_b<k)l=mid+1;
		else r=mid;
	}
	cout<<red(qpow(10,l),1)<<endl;
}
/*

*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}