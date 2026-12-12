#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=3e3+5;
int n,m,q;
map<pair<pii,pii>,int> mp;
random_device rd;
unsigned seed=rd();
mt19937 rng(seed);
int lowbit(int x){return x&-x;}
struct BIT {
    int tree[N][N];
    inline void modify(int x,int y,int s) {
        while (x<=n) {
            int y_=y;
            while (y_<=m) {
                tree[x][y_]+=s;
                y_+=lowbit(y_);
            }
            x+=lowbit(x);
        }
    }
    inline void modify_(int x_1,int y_1,int x_2,int y_2,int s) {
        modify(x_1,y_1,s);
        modify(x_2+1,y_1,-s);
        modify(x_1,y_2+1,-s);
        modify(x_2+1,y_2+1,s);
    }
    inline int query(int x,int y) {
        int ans=0;
        while (x) {
            int y_=y;
            while (y_) {
                ans+=tree[x][y_];
                y_-=lowbit(y_);
            }
            x-=lowbit(x);
        }
        return ans;
    }
}bit;
inline void solve() {
    cin>>n>>m>>q;
    for (int i=1;i<=q;i++) {
        int op,x_1,y_1,x_2,y_2;
        cin>>op>>x_1>>y_1>>x_2>>y_2;
        if (op==1) {
            mp[{{x_1,y_1},{x_2,y_2}}]=rng();
            bit.modify_(x_1,y_1,x_2,y_2,mp[{{x_1,y_1},{x_2,y_2}}]);
        }
        if (op==2) bit.modify_(x_1,y_1,x_2,y_2,-mp[{{x_1,y_1},{x_2,y_2}}]);
        if (op==3) {
            if (bit.query(x_1,y_1)==bit.query(x_2,y_2))cout<<"Yes"<<endl;
            else cout<<"No"<<endl;
        }
    }
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}