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
int n,m;
set<pii>st_1,st_2,st_3;
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {
		int a,b;
		cin>>a>>b;
		st_1.insert({a,b});
	}
	for (int i=1;i<=m;i++) {
		int a,b;
		cin>>a>>b;
		st_2.insert({a,b});
		st_3.insert({a,b});
	}
	pii dt={st_2.begin()->first-st_1.begin()->first,st_2.begin()->second-st_1.begin()->second};
	for (auto [a,b]:st_1) {
		if (st_2.find({a+dt.first,b+dt.second})!=st_2.end())st_2.erase({a+dt.first,b+dt.second});
		else {
			cout<<-1<<endl;
			return;
		}
	}
	if (st_2.empty()) {
		cout<<1<<endl;
		cout<<dt.first<<" "<<dt.second<<endl;
		return;
	}
	pii bt=dt;
	dt={prev(st_2.end())->first-prev(st_1.end())->first,prev(st_2.end())->second-prev(st_1.end())->second};
	for (auto [a,b]:st_1) {
		if (st_3.find({a+dt.first,b+dt.second})==st_3.end()){
			cout<<-1<<endl;
			return;
		}
	}
	for (auto [a,b]:st_1)
		if (st_2.find({a+dt.first,b+dt.second})!=st_2.end())
			st_2.erase({a+dt.first,b+dt.second});
	if (st_2.empty()) {
		cout<<2<<endl;
		cout<<bt.first<<" "<<bt.second<<endl;
		cout<<dt.first<<" "<<dt.second<<endl;
		return;
	}
	cout<<-1<<endl;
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