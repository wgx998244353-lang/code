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
constexpr int N=3e5+5;
int n,q,z,w[N],sum[N],a[N],b[N];
bool ck(int at,int bt,int x) {
	if (at+bt<=a[x])return true;
	if (at+bt>sum[x])return false;
	int l=1,r=x;
	while (l<r) {
		int mid=(l+r)/2;
		if (at+bt>sum[mid])l=mid+1;
		else r=mid;
	}
	if (at<bt)swap(at,bt);
	if (min(b[l],sum[l]-at)>=bt)return true;
	return false;
}
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<=n;i++)cin>>w[i];
	sort(w+1,w+n+1);
	bool flag=false;
	for (int i=1;i<=n;i++) {
		if (w[i]>sum[i-1]+1)flag=true;
		if (flag) {
			sum[i]=sum[i-1];
			a[i]=a[i-1];
			b[i]=b[i-1];
		}
		else {
			sum[i]=sum[i-1]+w[i];
			if (a[i-1]/2+1>=w[i]&&a[i-1]==b[i-1]) {
				a[i]=a[i-1]+w[i];
				b[i]=b[i-1]+w[i];
			}
			else {
				a[i]=a[i-1];
				b[i]=min(b[i-1],sum[i-1]-w[i]+1);
			}
		}
	}
	cin>>z;
	int v=0;
	for (int i=1;i<=q;i++) {
		int j,c,d;
		cin>>j>>c>>d;
		int k=j-v*z,at=c-v*z,bt=d-v*z;
		if (w[1]>k) {
			if (!at&&!bt) {
				cout<<"Yes"<<endl;
				v+=i;
			}
			else cout<<"No"<<endl;
			continue;
		}
		int l=1,r=n;
		while (l<=r) {
			int mid=(l+r)/2;
			if (w[mid]<=k)l=mid+1;
			else r=mid-1;
		}
		if (ck(at,bt,r)) {
			cout<<"Yes"<<endl;
			v+=i;
		}
		else cout<<"No"<<endl;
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