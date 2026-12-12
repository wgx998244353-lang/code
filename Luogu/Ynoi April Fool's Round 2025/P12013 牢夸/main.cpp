#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
const int N=1e6+5;
int n,m,a[N];
struct node{int l,r,ans,tag;};
struct segtree{
	node tree[N*4];
	void add(int p,int s){
		tree[p].ans+=s;
		tree[p].tag+=s;
	}
	void down(int p){
		if(tree[p].tag){
			add(p*2,tree[p].tag);
			add(p*2+1,tree[p].tag);
			tree[p].tag=0;
		}
	}
	void up(int p){
		tree[p].ans=max(tree[p*2].ans,tree[p*2+1].ans);
	}
	void build(int p,int l,int r,int op){
		tree[p].l=l;tree[p].r=r;
		if(l==r){
			if(!op)tree[p].ans=a[l]+a[l+1];
			else tree[p].ans=a[l]+a[l+1]+a[l+2];
			return;
		}
		int mid=(l+r)/2;
		build(p*2,l,mid,op);
		build(p*2+1,mid+1,r,op);
		up(p);
	}
	void modify(int p,int l,int r,int s){
		if(l<1||l>r)return;
		if(l<=tree[p].l&&tree[p].r<=r){
			add(p,s);
			return;
		}
		down(p);
		if(l<=tree[p*2].r)modify(p*2,l,r,s);
		if(tree[p*2+1].l<=r)modify(p*2+1,l,r,s);
		up(p);
	}
	int query(int p,int l,int r){
		if(l>r)return -1e9;
		if(l<=tree[p].l&&tree[p].r<=r)return tree[p].ans;
		down(p);
		int ans=-1e18;
		if(l<=tree[p*2].r)ans=max(ans,query(p*2,l,r));
		if(tree[p*2+1].l<=r)ans=max(ans,query(p*2+1,l,r));
		return ans;
	}
}seg_1,seg_2;
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	seg_1.build(1,1,n-1,0);
	seg_2.build(1,1,n-2,1);
	for(int i=1;i<=m;i++){
		int op,l,r,x;
		cin>>op>>l>>r;
		if(op==1){
			cin>>x;
			if(l==r){
				seg_1.modify(1,l-1,l-1,x);
				if(r+1<=n)seg_1.modify(1,r,r,x);
				seg_2.modify(1,l-2,l-2,x);
				if(l+1<=n)seg_2.modify(1,l-1,l-1,x);
				if(l+2<=n)seg_2.modify(1,l,l,x);
				continue;
			}
			seg_1.modify(1,l-1,l-1,x);
			seg_1.modify(1,l,r-1,x*2);
			if(r+1<=n)seg_1.modify(1,r,r,x);
			seg_2.modify(1,l-2,l-2,x);
			seg_2.modify(1,l-1,l-1,x*2);
			seg_2.modify(1,l,r-2,x*3);
			if(r+1<=n)seg_2.modify(1,r-1,r-1,x*2);
			if(r+2<=n)seg_2.modify(1,r,r,x);
		}
		else{
			int bt=seg_1.query(1,l,r-1);
			int dt=seg_2.query(1,l,r-2);
			if(bt*3>=dt*2){
				if(bt==0){
					cout<<"0/1"<<endl;
					continue;
				}
				if(bt%2==0)cout<<bt/2<<"/1"<<endl;
				else cout<<bt<<"/2"<<endl;
			}
			else{
				if(dt==0){
					cout<<"0/1"<<endl;
					continue;
				}
				if(dt%3==0)cout<<dt/3<<"/1"<<endl;
				else cout<<dt<<"/3"<<endl;
			}
		}
	}
}
/*

*/
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);cout.tie(nullptr);
	int T=1;
//	cin>>T;
	while(T--)solve();
	return 0;
}
/*
5 6 6 7

5 5 5 6
1 0 1 0


*/