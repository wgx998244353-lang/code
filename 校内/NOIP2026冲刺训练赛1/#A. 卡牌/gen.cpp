#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
int Random(int l,int r){
	int x=413768;
	return (rand()*x%r)+l;
}
inline void solve() {
	int n=Random(1ll,1000ll);
	cout<<n<<endl;
	for(int i=1;i<=n;i++)cout<<Random(1ll,100000ll)<<" "<<Random(1ll,100000ll)<<endl;
}
/*
*/
signed main() {
	freopen("cardd.in","w",stdout);
	struct _timeb Tim;
	_ftime(&Tim);
	srand(Tim.millitm);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}
