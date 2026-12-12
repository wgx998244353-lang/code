#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5,B=1000;
int n,q,ans[N],Ans;
struct fam{int x,y,val,id;}a[N],b[N];
void init_Fi(fam a[]){
    sort(a+1,a+n+1,[](const fam &a,const fam &b){
        return a.val<b.val;
    });
    a[1].x=1;
    for(int i=2;i<=n;i++){
        if(a[i].val!=a[i-1].val)a[i].x=a[i-1].x+1;
        else a[i].x=a[i-1].x;
    }
    sort(a+1,a+n+1,[](const fam &a,const fam &b){
        return a.id<b.id;
    });
}
void init_Se(fam a[],fam b[]){
    sort(b+1,b+n+1,[](const fam &a,const fam &b){
        return a.val<b.val;
    });
    for(int i=1;i<=n;i++){
        int l=1,r=n;
        while(l<=r){
            int mid=(l+r)/2;
            if(b[mid].val<=a[i].val)l=mid+1;
            else r=mid-1;
        }
        a[i].y=b[r].x;
    }
    sort(b+1,b+n+1,[](const fam &a,const fam &b){
        return a.id<b.id;
    });
}
struct toge{int x,y,id;}dt[N];
struct node{int ans,sum;};
int lowbit(int x){return x&-x;}
struct Fenwick{
    node tree[N];
    void modify(int x,pii val){
        while(x<=n){
            tree[x].sum+=val.first;
            tree[x].ans+=val.second;
            x+=lowbit(x);
        }
    }
    node query(int l,int r){
        int sum=0,ans=0;
        l--;
        while(r){
            sum+=tree[r].sum;
            ans+=tree[r].ans;
            r-=lowbit(r);
        }
        while(l){
            sum-=tree[l].sum;
            ans-=tree[l].ans;
            l-=lowbit(l);
        }
        return {ans,sum};
    }
}Fen[2];
int get_val(fam at,int op){
    int L=0,R=0;
    node Fi=Fen[op].query(1,at.y);
    node Se=Fen[op].query(at.y+1,n);
    L=Fi.sum*at.val-Fi.ans;
    R=Se.ans-Se.sum*at.val;
    return L+R;
}
void add(int x,int op){
    if(op==0){
        Ans+=get_val(a[x],1);
        Fen[0].modify(a[x].x,{1,a[x].val});
    }
    else{
        Ans+=get_val(b[x],0);
        Fen[1].modify(b[x].x,{1,b[x].val});
    }
}
void red(int x,int op){
    if(op==0){
        Ans-=get_val(a[x],1);
        Fen[0].modify(a[x].x,{-1,-a[x].val});
    }
    else{
        Ans-=get_val(b[x],0);
        Fen[1].modify(b[x].x,{-1,-b[x].val});
    }
}
inline void solve() {
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>a[i].val;
        a[i].id=i;
    }
    for(int i=1;i<=n;i++){
        cin>>b[i].val;
        b[i].id=i;
    }
    init_Fi(a);init_Fi(b);
    init_Se(a,b);init_Se(b,a);
    cin>>q;
    for(int i=1;i<=q;i++){
        int x,y;
        cin>>x>>y;
        dt[i]={x,y,i};
    }
    sort(dt+1,dt+q+1,[](const toge &a,const toge &b){
        if(a.x/B!=b.x/B)return a.x/B<b.x/B;
        if((a.x/B)&1)return a.y>b.y;
        return a.y<b.y;
    });
    int X=0,Y=0;
    for(int i=1;i<=q;i++){
        int x=dt[i].x,y=dt[i].y;
        while(x<X){
            red(X,0);
            X--;
        }
        while(X<x){
            X++;
            add(X,0);
        }
        while(y<Y){
            red(Y,1);
            Y--;
        }
        while(Y<y){
            Y++;
            add(Y,1);
        }
        ans[dt[i].id]=Ans;
    }
    for(int i=1;i<=q;i++)cout<<ans[i]<<endl;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
    // cin>>T;
	while (T--){solve();}
	return 0;
}