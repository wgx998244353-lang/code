#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=2e5+5;
int n,m,q,mx[21][N],mn[21][N],log_2[N];
int ans_mx(int l,int r){
    int lg=log_2[r-l+1];
    return max(mx[lg][l],mx[lg][r-(1ll<<lg)+1]);
}
int ans_mn(int l,int r){
    int lg=log_2[r-l+1];
    return min(mn[lg][l],mn[lg][r-(1ll<<lg)+1]);
}
unordered_map<int,pii>ans[N];
unordered_map<int,bool>vis[N];
pii dfs(int l,int r){
    if(vis[l].count(r)&&vis[l][r])return ans[l][r];
    vis[l][r]=1;
    ans[l][r]={l,r};
    if(ans_mn(l,r-1)<l)ans[l][r]=dfs(ans_mn(l,r-1),r);
    else if(r<ans_mx(l+1,r))ans[l][r]=dfs(l,ans_mx(l+1,r));
    return ans[l][r];
}
void solve(){
    cin>>n>>m;
    log_2[1]=0;
    for(int i=2;i<=n;i++)log_2[i]=log_2[i/2]+1;
    for(int i=1;i<=n;i++)mn[0][i]=mx[0][i]=i;
    for(int i=1;i<=m;i++){
        int x,y;
        cin>>x>>y;
        mx[0][x]=max(mx[0][x],y);
        mn[0][x]=min(mn[0][x],y);
    }
    for(int j=1;j<=20;j++)
        for(int i=1;i+(1ll<<j)-1<=n;i++){
            mx[j][i]=max(mx[j-1][i],mx[j-1][i+(1ll<<(j-1))]);
            mn[j][i]=min(mn[j-1][i],mn[j-1][i+(1ll<<(j-1))]);
        }
    cin>>q;
    for(int i=1;i<=q;i++){
        int a,b,c,d;
        cin>>a>>b>>c>>d;
        pii dt=dfs(a,b);
        int l=dt.first,r=dt.second;
        if(l<=c&&d<=r)cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T=1;
    //	cin>>T;
    while(T--)solve();
    return 0;
}
