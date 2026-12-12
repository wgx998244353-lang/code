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
int n,q,a[N],d[N];
set<int>st[N];
set<int>e,f;
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<=n;i++){st[0].insert(i);}
	e.insert(0);
	int ans=0;
	for (int i=1;i<=q;i++) {
		int op,x;
		cin>>op;
		if (op==1) {
			cin>>x;
			ans^=a[x];
			st[a[x]].erase(x);
			if (!st[a[x]].size())e.erase(a[x]);
			a[x]++;
			ans^=a[x];
			if (!st[a[x]].size())e.insert(a[x]);
			st[a[x]].insert(x);
		}
		else {
			int f1=0;
			for (auto it_=e.begin();it_!=e.end();it_++) {
				int qt=*it_;
				if (qt==0) {
					f1=1;
					f.insert(0);
					continue;
				}
				for (auto it=st[qt].begin();it!=st[qt].end();it++) {a[*it]--;}
				st[qt-1]=st[qt];
				st[qt].clear();
				if (qt==1&&f1)continue;
				f.insert(qt-1);
			}
			e=f;
			f.clear();
			ans=0;
			for (auto it_=e.begin();it_!=e.end();it_++) {
				int qt=*it_;
				if (st[qt].size()%2==1)ans^=qt;
			}
		}
		cout<<ans<<endl;
	}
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