#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
constexpr int N=1e5+5;
int n,a[N],ls[N],rs[N],fa[N],stk[N],top;
inline int build() {
	top=0;
	for (int i=1;i<=n;i++) {
		int last=0;
		while (top&&a[stk[top]]>a[i])last=stk[top--];
		if (top)rs[stk[top]]=i,fa[i]=stk[top];
		if (last)ls[i]=last,fa[last]=i;
		stk[++top]=i;
	}
	return stk[1];
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	build();
	for (int i=1;i<=n;i++)cout<<fa[i]<<" "<<ls[i]<<" "<<rs[i]<<endl;
	return 0;
}
