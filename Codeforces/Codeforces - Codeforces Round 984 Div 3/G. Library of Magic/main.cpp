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
int n,a[15],t1;
inline void solve() {
    cin>>n;
    cout<<"xor 1 "<<n<<endl;
    int op;
    cin>>op;
    if (!op) {
        int x=0;
        for (int i=1;i<=60;i++) {
            if ((1ll<<i)>n)break;
            cout<<"xor 1 "<<(1ll<<i)-1<<endl;
            int x_;
            cin>>x_;
            if (x_!=0) {
                x=x_;
                break;
            }
        }
        a[1]=x;
        int l=a[1]+1,r=n;
        while (l<r) {
            int mid=(l+r)/2;
            cout<<"xor "<<a[1]+1<<" "<<mid<<endl;
            int x_;
            cin>>x_;
            if (x_==0)l=mid+1;
            else r=mid;
        }
        a[2]=l;
        a[3]=op^a[1]^a[2];
        cout<<"ans ";
        for (int i=1;i<=3;i++)cout<<a[i]<<" ";
        cout<<endl;
    }
    else {
        a[0]=0;
        for (int i=1;i<=2;i++) {
            int l=a[i-1]+1,r=n;
            while (l<r) {
                int mid=(l+r)/2;
                cout<<"xor "<<a[i-1]+1<<" "<<mid<<endl;
                int x_;
                cin>>x_;
                if (x_==0)l=mid+1;
                else r=mid;
            }
            a[i]=l;
        }
        a[3]=op^a[1]^a[2];
        cout<<"ans ";
        for (int i=1;i<=3;i++)cout<<a[i]<<" ";
        cout<<endl;
    }
}
/*
288230376151711744
288230376151711744

1000000000000000000 864691128455135232 576460752303423488 288230376151711744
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