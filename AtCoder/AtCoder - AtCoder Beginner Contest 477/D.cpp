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
constexpr int N=3e5+5;
int n,q,vis[N],col_[N],vd[N];
struct edge{int t,col;}e[N];
inline void solve() {
	cin>>n>>q;
	int col=0,t=0;
	for (int i=1;i<=n;i++)col_[i]=vis[i]=0;
	for (int i=1;i<=q;i++) {
		int op,x;
		char c;
		cin>>op;
		if (op==1) {
			cin>>x;
			if (!vis[x]&&vd[x]<t)col_[x]=col;
			if (vis[x])vd[x]=i;
			vis[x]^=1;
		}
		else {
			cin>>c;
			col=c-'a';
			t=i;
		}
	}
	for (int i=1;i<=n;i++) {
		if (!vis[i]&&vd[i]<t)col_[i]=col;
		cout<<char(col_[i]+'a');
	}
	cout<<endl;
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