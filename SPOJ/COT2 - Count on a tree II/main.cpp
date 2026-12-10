#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5,B=317;
int n,m,t1,a[N],ans[N],vis[N],cnt[N],val,id[N];
vector<int>Edge[N];
struct Dic{int val,id;}dic[N];
struct Node{int l,r,id,w;}node[N];
void add_val(int id){
    if(!cnt[a[id]])val++; 
    cnt[a[id]]++;
}
void red_val(int id){
    cnt[a[id]]--;
    if(!cnt[a[id]])val--; 
}
void modify(int x){
    if(!vis[x])add_val(x);
    else red_val(x);
    vis[x]^=1;
}
int dep[N],fat[N][21],in[N],out[N],tot;
void dfs(int u,int fa){
    in[u]=++tot;
    id[tot]=u;
    dep[u]=dep[fa]+1;
    fat[u][0]=fa;
    for(int i=1;i<=20;i++)fat[u][i]=fat[fat[u][i-1]][i-1];
    for(int i=0;i<(int)Edge[u].size();i++){
        int v=Edge[u][i];
        if(v==fa)continue;
        dfs(v,u);
    }
    out[u]=++tot;
    id[tot]=u;
}
int LCA(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int i=20;i>=0;i--)
        if(dep[fat[u][i]]>=dep[v])
            u=fat[u][i];
    if(u==v)return u;
    for(int i=20;i>=0;i--)
        if(fat[u][i]!=fat[v][i]){
            u=fat[u][i];
            v=fat[v][i];
        }
    return fat[u][0];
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
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        Edge[u].push_back(v);
        Edge[v].push_back(u);
    }
    dfs(1,0);
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        if(in[u]>in[v])swap(u,v);
        int lca=LCA(u,v);
        if(lca==u)node[i]={in[u],in[v],i,0};
        else node[i]={out[u],in[v],i,lca};
    }
    sort(node+1,node+m+1,[](const Node &id_a,const Node &id_b){
        if(id_a.l/B!=id_b.l/B)return id_a.l/B<id_b.l/B;
        if((id_a.l/B)&1)return id_a.r>id_b.r;
        return id_a.r<id_b.r;
    });
    int L=1,R=0;
    for(int i=1;i<=m;i++){
        int l=node[i].l,r=node[i].r;
        while(l<L){
            L--;
            modify(id[L]);
        }
        while(R<r){
            R++;
            modify(id[R]);
        }
        while(L<l){
            modify(id[L]);
            L++;
        }
        while(r<R){
            modify(id[R]);
            R--;
        }
        int w=node[i].w;
        if(w)modify(w);
        ans[node[i].id]=val;
        if(w)modify(w);
    }
    for(int i=1;i<=m;i++)cout<<ans[i]<<endl;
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