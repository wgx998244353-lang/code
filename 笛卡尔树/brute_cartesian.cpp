#include<bits/stdc++.h>
using namespace std;
constexpr int N=1005;
int n,a[N],ls[N],rs[N],fa[N];
int build(int l,int r) {
	if (l>r)return 0;
	int u=l;
	for (int i=l;i<=r;i++)if (a[i]<a[u])u=i;
	ls[u]=build(l,u-1);
	rs[u]=build(u+1,r);
	if (ls[u])fa[ls[u]]=u;
	if (rs[u])fa[rs[u]]=u;
	return u;
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	int rt=build(1,n);
	fa[rt]=0;
	for (int i=1;i<=n;i++)cout<<fa[i]<<" "<<ls[i]<<" "<<rs[i]<<endl;
	return 0;
}
