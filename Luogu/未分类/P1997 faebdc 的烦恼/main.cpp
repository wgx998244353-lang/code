#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e6+5,B=317;
int n,q,a[N],ans[N],sum[N],mx,val[N];
struct node{int l,r,id;}dt[N*2];
void add(int x){
	sum[ans[a[x]]]--;
	ans[a[x]]++;
	sum[ans[a[x]]]++;
	if(sum[mx+1])mx++;
}
void red(int x){
	sum[ans[a[x]]]--;
	ans[a[x]]--;
	sum[ans[a[x]]]++;
	if(!sum[mx])mx--;
}
bool Check(int l,int r,int L,int R){
	if(r<L||R<l)return false;
	return true;
}
void solve(){
	cin>>n>>q;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		a[i]+=(int)1e5;
	}
	for(int i=1;i<=q;i++){
		int l,r;
		cin>>l>>r;
		dt[i]={l,r,i};
	}
	sort(dt+1,dt+q+1,[](const node &a,const node &b){
		if(a.l/B!=b.l/B)return a.l/B<b.l/B;
		if((a.l/B)&1)return a.r<b.r;
		return a.r>b.r;
	});
	sum[0]=(int)1e18;
	int L=1,R=0;
	for(int i=1;i<=q;i++){
		int l=dt[i].l,r=dt[i].r;
		if(!Check(l,r,L,R)){
			for(int j=L;j<=R;j++)red(j);
			mx=0;
			L=l;R=l-1;
		}
		while(L<l){
			red(L);
			L++;
		}
		while(l<L){
			L--;
			add(L);
		}
		while(r<R){
			red(R);
			R--;
		}
		while(R<r){
			R++;
			add(R);
		}
		val[dt[i].id]=mx;
	}
	for(int i=1;i<=q;i++)cout<<val[i]<<endl;
}
signed main(){
//	freopen("brave.in","r",stdin);
//	freopen("brave.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int c,T=1;
//	cin>>c>>T;
	while(T--)solve();
	return 0;
}
