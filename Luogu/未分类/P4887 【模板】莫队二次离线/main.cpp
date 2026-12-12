#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5,B=317;
int n,m,k,a[N],cnt[N],ans[N],g[N],h[N],true_id[N];
struct Ask{int l,r,id;}ask[N];
vector<int>vt;
struct true_query{int l,r,op,id;};
vector<true_query>query[N];
void solve(int c_){
    cin>>n>>m>>k;
    for(int i=1;i<=n;i++)cin>>a[i];
    for(int i=0;i<(1ll<<14);i++){
        int sum=0;
        for(int j=0;j<14;j++)
            if(i&(1ll<<j))sum++;
        if(sum==k)vt.push_back(i);
    }
    for(int i=1;i<=n;i++){
        g[i]=cnt[a[i]];
        for(int j=0;j<(int)vt.size();j++)
            cnt[a[i]^vt[j]]++;
        h[i]=cnt[a[i]];
    }
    for(int i=0;i<(1ll<<14);i++)cnt[i]=0;
    for(int i=1;i<=m;i++){
        int l,r;
        cin>>l>>r;
        ask[i]={l,r,i};
    }
    sort(ask+1,ask+m+1,[](const Ask &id_a,const Ask &id_b){
        if(id_a.l/B!=id_b.l/B)return id_a.l/B<id_b.l/B;
        if((id_a.l/B)&1)return id_a.r<id_b.r;
        return id_a.r>id_b.r;
    });
    int L=1,R=0;
    for(int i=1;i<=m;i++){
        int l=ask[i].l,r=ask[i].r;
        if(l<L){
            for(int j=l;j<L;j++)ans[i]-=h[j];
            query[R].push_back({l,L-1,1,i});
            L=l;
        }
        if(R<r){
            for(int j=R+1;j<=r;j++)ans[i]+=g[j];
            if(L!=1)query[L-1].push_back({R+1,r,-1,i});
            R=r;
        }
        if(L<l){
            for(int j=L;j<l;j++)ans[i]+=h[j];
            query[R].push_back({L,l-1,-1,i});
            L=l;
        }
        if(r<R){
            for(int j=r+1;j<=R;j++)ans[i]-=g[j];
            if(L!=1)query[L-1].push_back({r+1,R,1,i});
            R=r;
        }
        true_id[ask[i].id]=i;
    }
    for(int i=1;i<=n;i++){
        for(int j=0;j<(int)vt.size();j++)
            cnt[a[i]^vt[j]]++;
        for(int j=0;j<(int)query[i].size();j++){
            true_query true_ask=query[i][j];
            for(int kt=true_ask.l;kt<=true_ask.r;kt++)
                ans[true_ask.id]+=cnt[a[kt]]*true_ask.op;
        }
    }
    for(int i=1;i<=m;i++)ans[i]+=ans[i-1];
    for(int i=1;i<=m;i++)cout<<ans[true_id[i]]<<endl;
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