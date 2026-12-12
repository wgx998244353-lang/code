#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
inline int qpow(int a,int b) {
	int s=1;
	while (b) {
		if (b&1){s*=a;}
		a*=a;
		b>>=1;
	}
	return s;
}
constexpr int N=1e5+5;
int n,a[N],b[N];
inline void solve() {
	cin>>n;
	int sum=0,mx=0,h=0;
	bool flag=true;
	for (int i=1;i<=n;i++) {
		int x;
		cin>>x;
		b[a[x]]--;
		if (!a[x])sum++;
		a[x]++;
		b[a[x]]++;
		h=max(h,a[x]);
		if (flag)mx=max(mx,i);
		else {
			if (b[a[x]]==sum-1&&b[a[x]+1]==1)mx=max(mx,i);
			if (b[a[x]]==1&&b[a[x]-1]==sum-1)mx=max(mx,i);
			if (b[1]==1&&b[h]==sum-1)mx=max(mx,i);
		}
		if (b[a[x]]==sum)flag=true;
		else flag=false;
	}
	cout<<mx<<endl;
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