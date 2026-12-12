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
constexpr int N=2e5+5;
int n,a[N];
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++)cin>>a[i];
    int dt=0;
    for (int i=1;i<=n;i++)dt^=a[i];
    if (dt!=0) {
        cout<<"NO"<<endl;
        return;
    }
    if (n%2==1) {
        cout<<"YES"<<endl;
        cout<<n-1<<endl;
        for (int i=1;i<=n-2;i+=2)cout<<i<<" ";
        for (int i=n-2;i>=1;i-=2)cout<<i<<" ";
        cout<<endl;
    }
    else {
        int qt=-1,b=0;
        for (int i=1;i<n;i++) {
            b^=a[i];
            if (b==0&&i%2==1)qt=i;
        }
        if (qt==-1) {
            cout<<"NO"<<endl;
            return;
        }
        cout<<"YES"<<endl;
        int qdt=0;
        for (int i=1;i<=qt-2;i+=2)qdt++;
        for (int i=qt-2;i>=1;i-=2)qdt++;
        for (int i=qt+1;i<=n-2;i+=2)qdt++;
        for (int i=n-2;i>=qt+1;i-=2)qdt++;
        cout<<qdt<<endl;
        for (int i=1;i<=qt-2;i+=2)cout<<i<<" ";
        for (int i=qt-2;i>=1;i-=2)cout<<i<<" ";
        for (int i=qt+1;i<=n-2;i+=2)cout<<i<<" ";
        for (int i=n-2;i>=qt+1;i-=2)cout<<i<<" ";
        cout<<endl;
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