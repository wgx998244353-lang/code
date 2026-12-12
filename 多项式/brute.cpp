#include<bits/stdc++.h>
using namespace std;
constexpr int mod=998244353;
int a[1005],b[1005];
int main() {
	ios::sync_with_stdio(false);
	int n,m;
	cin>>n>>m;
	for (int i=0;i<=n;i++)cin>>a[i];
	for (int i=0;i<=m;i++)cin>>b[i];
	for (int k=0;k<=n+m;k++) {
		long long s=0;
		for (int i=max(0,k-m);i<=min(n,k);i++)s=(s+(long long)a[i]*b[k-i])%mod;
		cout<<s<<" ";
	}
	cout<<endl;
	return 0;
}
