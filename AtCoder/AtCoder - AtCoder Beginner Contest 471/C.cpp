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
constexpr int N=5e5+5;
int n,a[N],l[N],r[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	a[++n]=0;
	sort(a+1,a+n+1);
	int id=0;
	for (int i=1;i<=n;i++)
		if (a[i]==0) {
			id=i;
			break;
		}
	for (int i=1;i<=n;i++) {
		l[i]=i-1;
		r[i]=i+1;
	}
	int ans=0;
	for (int i=2;i<=n;i++) {
		int mn=1e18;
		if (l[id]!=0)mn=min(mn,a[id]-a[l[id]]);
		if (r[id]!=n+1)mn=min(mn,a[r[id]]-a[id]);
		ans+=mn;
		int l_id=l[id],r_id=r[id];
		r[l_id]=r_id;
		l[r_id]=l_id;
		if (l[id]!=0&&mn==a[id]-a[l[id]])id=l[id];
		else if (r[id]!=n+1&&mn==a[r[id]]-a[id])id=r[id];
	}
	cout<<ans<<endl;
}
/*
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