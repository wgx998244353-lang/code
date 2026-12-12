#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
inline int read()
{
    int x=0,f=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')
            f=-1;
        ch=getchar();
    }
    while(ch>='0' && ch<='9')
        x=x*10+ch-'0',ch=getchar();
    return x*f;
}
void write(int x)
{
    if(x<0)
        putchar('-'),x=-x;
    if(x>9)
        write(x/10);
    putchar(x%10+'0');
    return;
}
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
constexpr int N=2e5+5,MAX=1e18;
int n,q,h[N],vis[N],d[N],st[N][25],L[N],R[N],ans[N];
struct node{int op,l,r,x;}e[N];
int get_ans(int l,int r) {
    int lg_2=(int)log2(r-l+1);
    return max(st[l][lg_2],st[r-(1<<lg_2)+1][lg_2]);
}
vector<pii>vt[N];
int sum[N];
int lowbit(int x){return x&-x;}
void modify(int x,int s) {
    while (x<=n+1) {
        sum[x]+=s;
        x+=lowbit(x);
    }
}
int query(int x) {
    int s=0;
    while (x) {
        s+=sum[x];
        x-=lowbit(x);
    }
    return s;
}
inline void solve() {
    cin>>n>>q;
    for (int i=1;i<=n;i++)cin>>h[i];
    bool flag=true;
    for (int i=1;i<=q;i++) {
        int op=0,l=0,r=0,x=0;
        cin>>op>>l;
        if (op!=4)flag=false;
        if (op==1)cin>>x;
        if (op==2)cin>>r>>x;
        if (op==3)cin>>r>>x;
        if (op==4)cin>>r;
        if (op==5)cin>>r;
        e[i]={op,l,r,x};
    }
    if (flag) {
        for (int i=1;i<=n;i++)st[i][0]=h[i];
        for (int j=1;j<=20;j++)
            for (int i=1;i+(1ll<<j)-1<=n;i++)
                st[i][j]=max(st[i][j-1],st[i+(1ll<<(j-1))][j-1]);
        L[1]=0;R[n]=n+1;
        for (int i=2;i<=n;i++) {
            if (get_ans(1,i-1)<=h[i]) {
                L[i]=0;
                continue;
            }
            int l=1,r=i-1;
            while (l<=r) {
                int mid=(l+r)/2;
                if (get_ans(mid,i-1)>h[i])l=mid+1;
                else r=mid-1;
            }
            L[i]=r;
        }
        for (int i=n-1;i>=1;i--) {
            if (get_ans(i+1,n)<=h[i]) {
                R[i]=n+1;
                continue;
            }
            int l=i+1,r=n;
            while (l<r) {
                int mid=(l+r)/2;
                if (get_ans(i+1,mid)<=h[i])l=mid+1;
                else r=mid;
            }
            R[i]=l;
        }
        // for (int i=1;i<=n;i++)cout<<L[i]<<" "<<i<<" "<<R[i]<<endl;
        for (int i=1;i<=n;i++)vt[L[i]].push_back({R[i],0});
        for (int i=1;i<=q;i++)vt[e[i].l].push_back({e[i].r,i});
        for (int i=n;i>=0;i--) {
            for (int j=0;j<(int)vt[i].size();j++) {
                int r=vt[i][j].first,id=vt[i][j].second;
                if (id)continue;
                modify(r,1);
            }
            for (int j=0;j<(int)vt[i].size();j++) {
                int r=vt[i][j].first,id=vt[i][j].second;
                if (!id)continue;
                ans[id]=query(r);
            }
        }
        for (int i=1;i<=q;i++)cout<<e[i].r-e[i].l+1-ans[i]<<endl;
        return;
    }
    for (int i=1;i<=q;i++) {
        if (e[i].op==1)h[e[i].l]=e[i].x;
        if (e[i].op==2) {
            for (int j=e[i].l;j<=e[i].r;j++)
                h[j]=e[i].x;
        }
        if (e[i].op==3) {
            for (int j=e[i].l;j<=e[i].r;j++)
                h[j]+=e[i].x;
        }
        if (e[i].op==4) {
            for (int j=e[i].l;j<=e[i].r;j++)vis[j]=0;
            int mx=-1e18;
            for (int j=e[i].l;j<=e[i].r;j++) {
                if (mx>h[j])vis[j]++;
                mx=max(mx,h[j]);
            }
            mx=-1e18;
            for (int j=e[i].r;j>=e[i].l;j--) {
                if (mx>h[j])vis[j]++;
                mx=max(mx,h[j]);
            }
            int ans=0;
            for (int j=e[i].l;j<=e[i].r;j++)
                if (vis[j]!=2)ans++;
            cout<<ans<<endl;
        }
        if (e[i].op==5) {
            int ans=0,id=0,mx=-1e18;
            d[e[i].l-1]=0;
            for (int j=e[i].l;j<=e[i].r;j++)d[j]=d[j-1]+h[j];
            for (int j=e[i].l;j<=e[i].r;j++) {
                if (j!=e[i].l&&h[j]>=mx)ans+=mx*(j-id)-(d[j-1]-d[id-1]);
                if (mx<h[j]) {
                    mx=h[j];
                    id=j;
                }
            }
            mx=-1e18;
            for (int j=e[i].r;j>=e[i].l;j--) {
                if (j!=e[i].r&&h[j]>mx)ans+=mx*(id-j)-(d[id]-d[j]);
                if (mx<h[j]) {
                    mx=h[j];
                    id=j;
                }
            }
            cout<<ans<<endl;
        }
    }
}
/*
*/
signed main() {
    // freopen("water.in","r",stdin);
    // freopen("water.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}
