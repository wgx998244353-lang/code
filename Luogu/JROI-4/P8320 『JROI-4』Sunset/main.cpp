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
		a=mul(a,a);
		b>>=1;
	}
	return s;
}
constexpr int N=1e5+5;
int n,a[N],t1,dt;
inline void solve() {
	cin>>n;
	dt=n;
	while (dt) {
		int x;
		cout<<"? 1"<<n<<endl;
		cin>>x;
		int l=1,r=n;
		while (l<r) {
			int mid=(l+r)/2;
			int x_;
			cout<<"? 1"<<mid<<endl;
			cin>>x_;
			if (x_<x)l=mid+1;
			else r=mid;
		}
		a[l]=dt;
		dt--;
		cout<<"? 2"<<l<<endl;
	}
	cout<<"! ";
	for (int i=1;i<=n;i++)cout<<a[i]<<" ";
	cout<<endl;
}
/*
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}