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
int n,q,x[N],p[N],a[N],b[N];
int ans(int l,int r) {return mul(add(red(b[r-2],b[l-1]),a[l-1]),qpow(a[r-1],mod-2));}
set<int>st;
inline void solve() {
	cin>>n>>q;
	a[0]=1;
	for (int i=1;i<=n;i++) {
		cin>>p[i];
		p[i]=mul(p[i],qpow(100,mod-2));
		a[i]=mul(a[i-1],p[i]);
		b[i]=add(b[i-1],a[i]);
	}
	st.insert(1);
	x[1]=1;
	st.insert(n+1);
	x[n+1]=1;
	int ans_=ans(1,n+1);
	for (int i=1;i<=q;i++) {
		int id;
		cin>>id;
		x[id]^=1;
		if (x[id]) {
			auto rt=st.upper_bound(id),lt=prev(rt);
			ans_=red(ans_,ans(*lt,*rt));
			ans_=add(ans_,ans(*lt,id));
			ans_=add(ans_,ans(id,*rt));
			st.insert(id);
		}
		else {
			st.erase(id);
			auto rt=st.upper_bound(id),lt=prev(rt);
			ans_=add(ans_,ans(*lt,*rt));
			ans_=red(ans_,ans(*lt,id));
			ans_=red(ans_,ans(id,*rt));
		}
		cout<<ans_<<endl;
	}
}
/*
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}