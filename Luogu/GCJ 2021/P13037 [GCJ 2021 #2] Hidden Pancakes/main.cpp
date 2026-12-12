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
constexpr int N=2e5+5;
int n,a[N],sz[N],cas;
stack<int>stk;
vector<int>e[N];
void dfs(int u) {
    sz[u]=1;
    for (int i=0;i<(int)e[u].size();i++) {
        int v=e[u][i];
        dfs(v);
        sz[u]+=sz[v];
    }
}
inline void solve() {
    cas++;
    for (int i=0;i<=n;i++)e[i].clear();
    cin>>n;
    bool flag=false;
    for (int i=1;i<=n;i++) {
        cin>>a[i];
        if (a[i]<1||a[i-1]-a[i]+1<0)flag=true;
    }
    cout<<"Case #"<<cas<<": ";
    if (flag) {
        cout<<0<<endl;
        return;
    }
    for (int i=1;i<=n;i++) {
        int sum=a[i-1]-a[i]+1;
        if (sum>stk.size()) {
            flag=true;
            continue;
        }
        if (sum) {
            sum--;
            int v=stk.top();
            stk.pop();
            while (sum) {
                int u=stk.top();
                e[u].push_back(v);
                stk.pop();
                sum--;
                v=u;
            }
            int u=i;
            e[u].push_back(v);
        }
        stk.push(i);
    }
    if (flag) {
        cout<<0<<endl;
        return;
    }
    int v=stk.top();
    stk.pop();
    while (!stk.empty()) {
        int u=stk.top();
        e[u].push_back(v);
        stk.pop();
        v=u;
    }
    int u=0;
    e[u].push_back(v);
    dfs(0);
    int ans=1,st=1;
    for (int i=1;i<=n+1;i++)ans=mul(ans,i);
    for (int i=0;i<=n;i++)st=mul(st,sz[i]);
    cout<<mul(ans,qpow(st,mod-2))<<endl;
}
/*

*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}