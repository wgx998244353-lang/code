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
constexpr int N=35;
int n,a[N][N],d[N*2],q,t1,vis[N];
struct edge{int x,y;}e[N*2];
inline void solve() {
    for (int i=0;i<=n*n;i++)d[i]=0;
    cin>>n;
    for (int i=1;i<=n;i++) {
        for (int j=1;j<=n;j++) {
            if (i+j<=2)a[i][j]=0;
            else a[i][j]=(1ll<<(i+j-2))*(i&1);
            cout<<a[i][j]<<" ";
        }
        cout<<endl;
    }
    fflush(stdout);
    cin>>q;
    while (q--){
        int k;
        cin>>k;
        int x=n,y=n;
        t1=0;
        while (1) {
            e[++t1]={x,y};
            if (x==1&&y==1)break;
            if (x!=1&&(k&a[x-1][y]))x--;
            else if (y!=1&&(k&a[x][y-1]))y--;
            else if (x!=1&&!a[x-1][y])x--;
            else y--;
        }
        for (int i=t1;i>=1;i--)cout<<e[i].x<<" "<<e[i].y<<endl;
        fflush(stdout);
    }
}
/*
*/
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}