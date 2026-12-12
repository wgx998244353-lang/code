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
constexpr int N=1e5+5;
int n,a[N],b[N],L[N],R[N],q[N];
int mi(int x) {
	if (x<0)return 0;
	return q[x];
}
int ans_(int l,int i,int r) {
	//j=l~i  2^(j-2)
	//j=i~r  2^(n-j-1)
	return mul(red(mi(i-1),mi(l-2)),red(mi(n-i),mi(n-r-1)));
}
int work1(int a[]) {
	stack<int>sk;
	sk.push(0);
	a[0]=1e18;
	for (int i=1;i<=n;i++) {
		while (!sk.empty()&&a[sk.top()]<=a[i])sk.pop();
		L[i]=sk.top()+1;
		sk.push(i);
	}
	while (!sk.empty())sk.pop();
	sk.push(n+1);
	a[n+1]=1e18;
	for (int i=n;i>=1;i--) {
		while (!sk.empty()&&a[sk.top()]<a[i])sk.pop();
		R[i]=sk.top()-1;
		sk.push(i);
	}
	int ans=0;
	// cout<<"work1:"<<endl;
	// for (int i=1;i<=n;i++)cout<<a[i]<<" ";
	// cout<<endl;
	// for (int i=1;i<=n;i++)cout<<L[i]<<" "<<R[i]<<" "<<ans_(L[i],i,R[i])<<endl;
	// cout<<endl;
	for (int i=1;i<=n;i++)ans=add(ans,mul(a[i],ans_(L[i],i,R[i])));
	return ans;
}
int work2(int a[],int b[]) {
	stack<int>sk;
	sk.push(0);
	a[0]=1e18;
	for (int i=1;i<=n;i++) {
		while (!sk.empty()&&(a[sk.top()]<=a[i]&&b[sk.top()]<=a[i]))sk.pop();
		L[i]=sk.top()+1;
		sk.push(i);
	}
	while (!sk.empty())sk.pop();
	sk.push(n+1);
	a[n+1]=1e18;
	for (int i=n;i>=1;i--) {
		while (!sk.empty()&&(a[sk.top()]<a[i]&&b[sk.top()]<=a[i]))sk.pop();
		R[i]=sk.top()-1;
		sk.push(i);
	}
	int ans=0;
	// cout<<"work2:"<<endl;
	// for (int i=1;i<=n;i++)cout<<a[i]<<" ";
	// cout<<endl;
	// for (int i=1;i<=n;i++)cout<<L[i]<<" "<<R[i]<<" "<<ans_(L[i],i,R[i])<<endl;
	// cout<<endl;
	for (int i=1;i<=n;i++)
		if (a[i]>=b[i])ans=add(ans,mul(a[i],ans_(L[i],i,R[i])));
	return ans;
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<=n;i++)cin>>b[i];
	q[0]=1;
	for (int i=1;i<=n;i++)q[i]=mul(q[i-1],2);
	int ans=red(work1(a),work2(a,b));
	ans=add(ans,red(work1(b),work2(b,a)));
	cout<<mul(ans,qpow(q[n],mod-2))<<endl;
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