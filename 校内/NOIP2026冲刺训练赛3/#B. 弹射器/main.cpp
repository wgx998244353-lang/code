#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=1e5+5;
int n,a[N],d[N],L[N][25],R[N][25];
int mx[25][N][25],mn[25][N][25];
pii get_ans_(int l,int r,int id) {
    int lg_2=(int)log2(r-l+1);
    return {min(mn[id][l][lg_2],mn[id][r-(1ll<<lg_2)+1][lg_2]),max(mx[id][l][lg_2],mx[id][r-(1ll<<lg_2)+1][lg_2])};
}
pii get_ans(int x,int len) {
    int lt=x,rt=x;
    for (int i=20;i>=0;i--)
        if (len>=(1ll<<i)) {
            len-=(1ll<<i);
            pii ans=get_ans_(lt,rt,i);
            lt=ans.first;rt=ans.second;
        }
    return {lt,rt};
}
bool ck(int x) {
    for (int i=1;i<=n;i++)d[i]=n+1;
    int id=n;
    for (int i=1;i<=n;i++) {
        pii ans=get_ans(i,x);
        int lt=ans.first,rt=ans.second;
        // cout<<lt<<" "<<rt<<endl;
        for (;rt<id;id--)d[id]=i;
        if (d[i]<lt)return false;
    }
    return true;
}
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++) {
        cin>>a[i];
        L[i][0]=max(i-a[i],1);
        R[i][0]=min(i+a[i],n);
    }
    for (int i=1;i<=n;i++) {
        mn[0][i][0]=L[i][0];
        mx[0][i][0]=R[i][0];
    }
    for (int k=1;k<=20;k++)
        for (int i=1;i+(1ll<<k)-1<=n;i++) {
            mx[0][i][k]=max(mx[0][i][k-1],mx[0][i+(1ll<<(k-1))][k-1]);
            mn[0][i][k]=min(mn[0][i][k-1],mn[0][i+(1ll<<(k-1))][k-1]);
        }
    for (int j=1;j<=20;j++) {
        for (int i=1;i<=n;i++) {
            pii ans=get_ans(i,1ll<<(j-1));
            int lt=ans.first,rt=ans.second;
            ans=get_ans_(lt,rt,j-1);
            L[i][j]=ans.first;R[i][j]=ans.second;
        }
        for (int i=1;i<=n;i++) {
            mn[j][i][0]=L[i][j];
            mx[j][i][0]=R[i][j];
        }
        for (int k=1;k<=20;k++)
            for (int i=1;i+(1ll<<k)-1<=n;i++) {
                mx[j][i][k]=max(mx[j][i][k-1],mx[j][i+(1ll<<(k-1))][k-1]);
                mn[j][i][k]=min(mn[j][i][k-1],mn[j][i+(1ll<<(k-1))][k-1]);
            }
    }
    // cout<<ck(1)<<endl;
    int l=1,r=n;
    while (l<r) {
        int mid=(l+r)/2;
        if (!ck(mid))l=mid+1;
        else r=mid;
    }
    cout<<l<<endl;
}
/*
*/
signed main() {
    freopen("jump.in","r",stdin);
    freopen("jump.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}
