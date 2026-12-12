
#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;

constexpr int N=1e5+5,LOG=20,B=450;

int n,m,a[N],b[N],ans[N];
int dep[N],fa[N][LOG];
int in[N],out[N],dfn[N],tot;
int cnt[N],vis[N],Ans;

vector<int>G[N];

struct query{
    int l,r,id,lca;
}q[N];

int bel[N];

void dfs(int u,int f){
    in[u]=++tot;
    dfn[tot]=u;

    dep[u]=dep[f]+1;
    fa[u][0]=f;

    for(int i=1;i<LOG;i++)
        fa[u][i]=fa[fa[u][i-1]][i-1];

    for(int v:G[u]){
        if(v==f)continue;
        dfs(v,u);
    }

    out[u]=++tot;
    dfn[tot]=u;
}

int LCA(int u,int v){
    if(dep[u]<dep[v])swap(u,v);

    for(int i=LOG-1;i>=0;i--)
        if(dep[fa[u][i]]>=dep[v])
            u=fa[u][i];

    if(u==v)return u;

    for(int i=LOG-1;i>=0;i--){
        if(fa[u][i]!=fa[v][i]){
            u=fa[u][i];
            v=fa[v][i];
        }
    }

    return fa[u][0];
}

// 根据题目修改
void add(int u){
    cnt[a[u]]++;
    if(cnt[a[u]]==1)Ans++;
}

// 根据题目修改
void del(int u){
    cnt[a[u]]--;
    if(cnt[a[u]]==0)Ans--;
}

void toggle(int pos){
    int u=dfn[pos];

    if(vis[u]){
        del(u);
        vis[u]=0;
    }
    else{
        add(u);
        vis[u]=1;
    }
}

bool cmp(const query &a,const query &b){
    if(bel[a.l]!=bel[b.l])
        return bel[a.l]<bel[b.l];

    if(bel[a.l]&1)
        return a.r<b.r;

    return a.r>b.r;
}

void solve(){
    cin>>n>>m;

    for(int i=1;i<=n;i++)
        cin>>a[i],b[i]=a[i];

    // 离散化
    sort(b+1,b+n+1);
    int totc=unique(b+1,b+n+1)-b-1;

    for(int i=1;i<=n;i++)
        a[i]=lower_bound(b+1,b+totc+1,a[i])-b;

    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    dfs(1,0);

    int len=max(1,(int)sqrt(2.0*n));

    for(int i=1;i<=2*n;i++)
        bel[i]=(i-1)/len+1;

    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;

        if(in[u]>in[v])swap(u,v);

        int w=LCA(u,v);

        if(w==u)
            q[i]={in[u],in[v],i,0};
        else
            q[i]={out[u],in[v],i,w};
    }

    sort(q+1,q+m+1,cmp);

    int l=1,r=0;

    for(int i=1;i<=m;i++){
        int ql=q[i].l,qr=q[i].r;

        while(l>ql)toggle(--l);
        while(r<qr)toggle(++r);
        while(l<ql)toggle(l++);
        while(r>qr)toggle(r--);

        if(q[i].lca){
            add(q[i].lca);
            ans[q[i].id]=Ans;
            del(q[i].lca);
        }
        else{
            ans[q[i].id]=Ans;
        }
    }

    for(int i=1;i<=m;i++)
        cout<<ans[i]<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}
