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
constexpr int N=3e5+5;
int n,a[N],L[N],R[N],f[N],sum[N],ans[N];
stack<int>sk;
vector<int>e[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=1;i<=n;i++) {
		L[i]=0;
		R[i]=n+1;
	}
	for (int i=1;i<=n;i++) {
		while (!sk.empty()&&a[sk.top()]>a[i]) {
			R[sk.top()]=i;
			sk.pop();
		}
		if (!sk.empty())L[i]=sk.top();
		sk.push(i);
	}
	int mn=1e18;
	for (int i=1;i<=n;i++) {
		ans[i]=add(ans[i],ans[i-1]);
		f[i]=add(red(sum[i-1],sum[L[i]]),ans[i]);
		if (mn>a[i]) {
			mn=a[i];
			f[i]=add(f[i],1);
		}
		sum[i]=add(sum[i-1],f[i]);
		ans[i]=add(ans[i],f[i]);
		ans[R[i]]=red(ans[R[i]],f[i]);
	}
	mn=1e18;
	int ans=0;
	for (int i=n;i>=1;i--) {
		if (mn>a[i]) {
			mn=a[i];
			ans=add(ans,f[i]);
		}
	}
	cout<<ans<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}