#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
inline int gcd(int a,int b) {
    if (!b)return a;
    return gcd(b,a%b);
}
inline int add(int a,int b){return (a+b)%mod;}
inline int red(int a,int b){return (a-b+mod)%mod;}
inline int mul(int a,int b){return (a%mod)*(b%mod)%mod;}
inline int qpow(int a,int b) {
    a%=mod;
    int s=1;
    while (b) {
        if (b&1){s=mul(s,a);}
        a=mul(a,a);
        b>>=1;
    }
    return s;
}
constexpr int N=3e5+5;
int n,sz[N],d[N],heavy[N],q[N],p[N],t1,mx;
vector<int>e[N];
void dfs(int u,int fa) {
    d[u]=d[fa]+1;
    mx=max(mx,d[u]);
    sz[u]=1;
    heavy[u]=-1;
    for (int i=0;i<(int)e[u].size();i++) {
        int v=e[u][i];
        dfs(v,u);
        sz[u]+=sz[v];
        if (heavy[u]==-1||sz[heavy[u]]<sz[v])heavy[u]=v;
    }
}
bool ck(int id,int x) {
    cout<<"? "<<id<<" "<<x<<endl;
    fflush(stdout);
    int dt;
    cin>>dt;
    if (dt)return true;
    return false;
}
bool cmp(int a,int b){return sz[a]<sz[b];}
inline void solve() {
    mx=-1e18;
    cin>>n;
    for (int i=1;i<=n;i++)e[i].clear();
    for (int i=2;i<=n;i++) {
        int fa;
        cin>>fa;
        e[fa].push_back(i);
    }
    d[0]=-1;
    dfs(1,0);
    int l=0,r=mx;
    while (l<r) {
        int mid=(l+r)/2;
        if (!ck(1,mid))l=mid+1;
        else r=mid;
    }
    if (l==0) {
        cout<<"! 1"<<endl;
        return;
    }
    int root=1;
    while (true) {
        t1=0;
        int cur=root;
        while (cur!=-1&&d[cur]<=l) {
            q[++t1]=cur;
            cur=heavy[cur];
        }
        for (int i=1;i<t1;i++)p[i]=sz[q[i]]-sz[q[i+1]];
        p[t1]=sz[q[t1]];
        int L=2,R=t1;
        while (L<=R) {
            int mid=0,s=0;
            for (int i=L;i<=R;i++)s+=p[i];
            int s_=0,mn=1e18;
            for (int i=L;i<=R;i++) {
                s_+=p[i];
                if (mn>abs(s_*2-s)) {
                    mn=abs(s_*2-s);
                    mid=i;
                }
            }
            if (ck(q[mid],l-d[q[mid]]))L=mid+1;
            else R=mid-1;
        }
        int u=q[R];
        if (l==d[u]) {
            cout<<"! "<<u<<endl;
            return;
        }
        int son=-1;
        for (int i=0;i<(int)e[u].size();i++) {
            int v=e[u][i];
            if (v==heavy[u])continue;
            son=v;
        }
        root=son;
    }
}
/*
 */
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}