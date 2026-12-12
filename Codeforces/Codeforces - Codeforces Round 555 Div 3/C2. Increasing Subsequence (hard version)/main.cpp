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
int n,a[N],d[N],t1;
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++)cin>>a[i];
    int L=1,R=n,s=-1e18;
    while (L<=R) {
        if (s>=a[L]&&s>=a[R]) {
            cout<<t1<<endl;
            for (int i=1;i<=t1;i++)
                if (!d[i])cout<<"L";
                else cout<<"R";
            cout<<endl;
            return;
        }
        if (s<a[L]&&s>=a[R]) {
            s=a[L];
            d[++t1]=0;
            L++;
        }
        else if (s<a[R]&&s>=a[L]) {
            s=a[R];
            d[++t1]=1;
            R--;
        }
        else if (a[L]<a[R]) {
            s=a[L];
            d[++t1]=0;
            L++;
        }
        else if (a[L]>a[R]) {
            s=a[R];
            d[++t1]=1;
            R--;
        }
        else if (a[L]==a[R]) {
            int sum_1=0,sum_2=0;
            int S=s;
            for (int i=L;i<=R;i++) {
                if (S>=a[i])break;
                S=a[i];
                sum_1++;
            }
            S=s;
            for (int i=R;i>=L;i--) {
                if (S>=a[i])break;
                S=a[i];
                sum_2++;
            }
            S=s;
            if (sum_1>sum_2) {
                for (int i=L;i<=R;i++) {
                    if (S>=a[i])break;
                    S=a[i];
                    d[++t1]=0;
                }
            }
            else {
                for (int i=R;i>=L;i--) {
                    if (S>=a[i])break;
                    S=a[i];
                    d[++t1]=1;
                }
            }
            cout<<t1<<endl;
            for (int i=1;i<=t1;i++)
                if (!d[i])cout<<"L";
                else cout<<"R";
            cout<<endl;
            return;
        }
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