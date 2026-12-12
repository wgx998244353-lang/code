#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=998244353;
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
int n;
inline void solve() {
    cin>>n;
    int l=1,r=n;
    cout<<"? "<<l<<" "<<r<<endl;
    cout.flush();
    int x;
    cin>>x;
    cout<<"? "<<l<<" "<<x<<endl;
    cout.flush();
    int y;
    cin>>y;
    if (x==y) {
        int L=1,R=x;
        while (L<=R) {
            int mid=(L+R)/2;
            cout<<"? "<<mid<<" "<<x<<endl;
            cout.flush();
            cin>>y;
            if (x==y)L=mid+1;
            else R=mid-1;
        }
        cout<<"! "<<R<<endl;
        cout.flush();
    }
    else {
        int L=1,R=x;
        while (L<R) {
            int mid=(L+R)/2;
            cout<<"? "<<x<<" "<<mid<<endl;
            cout.flush();
            cin>>y;
            if (x!=y)L=mid+1;
            else R=mid;
        }
        cout<<"! "<<L<<endl;
        cout.flush();
    }
}
/*
*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}