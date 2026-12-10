#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5,B=317,K=25000;
int n,m,t1,a[N],ans[K+5],vis[K+5],cnt[N],L[N];
bitset<N>bit[K+5],val;
struct Dic{int val,id;}dic[N];
struct Node{int l,r,id;}node[N];
void add_val(int id){
    val.set(L[a[id]]+cnt[a[id]]);
    cnt[a[id]]++;
}
void red_val(int id){
    cnt[a[id]]--;
    val.reset(L[a[id]]+cnt[a[id]]);
}
void work(int len){
    for(int i=1;i<=len;i++)vis[i]=ans[i]=0;
    t1=0;
    for(int i=1;i<=len;i++){
        for(int j=1;j<=3;j++){
            t1++;
            cin>>node[t1].l>>node[t1].r;
            node[t1].id=i;
            ans[i]+=node[t1].r-node[t1].l+1;
        }
    }
    sort(node+1,node+t1+1,[](const Node &id_a,const Node &id_b){
        if(id_a.l/B!=id_b.l/B)return id_a.l/B<id_b.l/B;
        if((id_a.l/B)&1)return id_a.r<id_b.r;
        return id_a.r>id_b.r;
    });
    int L=1,R=0;
    for(int i=1;i<=t1;i++){
        int l=node[i].l,r=node[i].r;
        while(l<L){
            L--;
            add_val(L);
        }
        while(R<r){
            R++;
            add_val(R);
        }
        while(L<l){
            red_val(L);
            L++;
        }
        while(r<R){
            red_val(R);
            R--;
        }
        int id=node[i].id;
        if(!vis[id]){
            bit[id]=val;
            vis[id]=1;
        }
        else bit[id]&=val;
    }
    for(int i=1;i<=len;i++)ans[i]-=3*bit[i].count();
    for(int i=1;i<=len;i++)cout<<ans[i]<<endl;
    for(int i=L;i<=R;i++)red_val(i);
}
void solve(int c_){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>dic[i].val;
        dic[i].id=i;
    }
    sort(dic+1,dic+n+1,[](const Dic &id_a,const Dic &id_b){
        return id_a.val<id_b.val;
    });
    a[dic[1].id]=1;
    for(int i=2;i<=n;i++){
        a[dic[i].id]=a[dic[i-1].id];
        if(dic[i].val!=dic[i-1].val)a[dic[i].id]++;
    }
    for(int i=1;i<=n;i++)L[i]=-1;
    for(int i=1;i<=n;i++)
        if(L[a[dic[i].id]]==-1)L[a[dic[i].id]]=i-1;
    for(int i=1;i<=m;i+=K)work(min(K,m-i+1));
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int c=0,T=1;
    // cin>>c;
    // cin>>T;
    while(T--)solve(c);
    return 0;
}
/*
*/