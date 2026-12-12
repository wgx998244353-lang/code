#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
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
		mul(a,a);
		b>>=1;
	}
	return s;
}
constexpr int N=6e5+5;
int n,m,a[N],f[N],L[N];
deque<int>q;
inline void solve() {
	for (int i=0;i<=n+1;i++)L[i]=f[i]=0;
	while (!q.empty()) {q.pop_front();}
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	a[n+1]=0;
	cin>>m;
	for (int i=1;i<=m;i++) {
		int l,r;
		cin>>l>>r;
		L[r+1]=max(L[r+1],l);
	}
	for (int i=1;i<=n+1;i++)L[i]=max(L[i],L[i-1]);
	q.push_back(0);
	for (int i=1;i<=n+1;i++) {
		while (!q.empty()&&q.front()<L[i])q.pop_front();
		f[i]=f[q.front()]+a[i];
		while (!q.empty()&&f[q.back()]>=f[i])q.pop_back();
		q.push_back(i);
	}
	cout<<f[n+1]<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}