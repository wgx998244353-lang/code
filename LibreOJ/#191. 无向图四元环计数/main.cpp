#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=2e5+5,B=316;
int n,m,deg[N],cnt_1[N],cnt_2[N];
struct edge{int u,v;}edge[N];
vector<int>Edge_t[N],Edge_f[N];
void solve(int c_){
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        deg[u]++;deg[v]++;
        edge[i]={u,v};
    }
    for(int i=1;i<=m;i++){
        int u=edge[i].u,v=edge[i].v;
        if(pii{deg[u],u}>pii{deg[v],v})swap(u,v);
        Edge_t[u].push_back(v);
        Edge_f[v].push_back(u);
    }
    int ans=0,all_sum=0;
    for(int i=1;i<=n;i++){
        int sum_1=0,sum_2=0,sum_3=0;
        for(int j=0;j<(int)Edge_t[i].size();j++)
            for(int k=0;k<(int)Edge_t[Edge_t[i][j]].size();k++)
                if(i!=Edge_t[Edge_t[i][j]][k]){
                    sum_1+=cnt_1[Edge_t[Edge_t[i][j]][k]];
                    cnt_1[Edge_t[Edge_t[i][j]][k]]++;
                }
        for(int j=0;j<(int)Edge_f[i].size();j++)
            for(int k=0;k<(int)Edge_t[Edge_f[i][j]].size();k++)
                if(i!=Edge_t[Edge_f[i][j]][k]){
                    sum_2+=cnt_1[Edge_t[Edge_f[i][j]][k]];
                    sum_3+=cnt_2[Edge_t[Edge_f[i][j]][k]];
                    cnt_2[Edge_t[Edge_f[i][j]][k]]++;
                }
        for(int j=0;j<(int)Edge_t[i].size();j++)
            for(int k=0;k<(int)Edge_t[Edge_t[i][j]].size();k++)
                if(i!=Edge_t[Edge_t[i][j]][k])
                    cnt_1[Edge_t[Edge_t[i][j]][k]]--;
        for(int j=0;j<(int)Edge_f[i].size();j++)
            for(int k=0;k<(int)Edge_t[Edge_f[i][j]].size();k++)
                if(i!=Edge_t[Edge_f[i][j]][k])
                    cnt_2[Edge_t[Edge_f[i][j]][k]]--;
        ans+=sum_1+sum_2;
        all_sum+=sum_3;
    }
    ans+=all_sum/2;
    cout<<ans<<endl;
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