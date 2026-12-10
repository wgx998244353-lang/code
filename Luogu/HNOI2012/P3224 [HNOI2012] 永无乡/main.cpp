#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5,M=1e6+5;
int n,m,a[N],sum,id[M];
set<pii>st[M];
void insert(int x,pii p){
    auto it=st[x].upper_bound({p.first,0});
    if(it!=st[x].begin()){
        it=prev(it);
        if(it->second+1==p.first){
            int l=it->first,r=p.second;
            st[x].erase(it);
            sum--;
            p={l,r};
        }
    }
    it=st[x].upper_bound({p.second,0});
    if(it!=st[x].end()){
        if(it->first-1==p.second){
            int l=p.first,r=it->second;
            st[x].erase(it);
            sum--;
            p={l,r};
        }
    }
    sum++;
    st[x].insert(p);
}
void solve(int c_){
    cin>>n>>m;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=1;i<=(int)1e6;i++)id[i]=i;
    for(int i=1;i<=n;i++)insert(a[i],{i,i});
    for(int i=1;i<=m;i++){
        int op,x,y;
        cin>>op;
        if(op==1){
            cin>>x>>y;
            int fx=id[x],fy=id[y];
            if(fx==fy)continue;
            if(st[fx].size()>st[fy].size()){
                swap(id[x],id[y]);
                fx=id[x];fy=id[y];
            }
            sum-=st[fx].size();
            for(auto it:st[fx])insert(fy,it);
            st[fx].clear();
        }
        else cout<<sum<<endl;
    }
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