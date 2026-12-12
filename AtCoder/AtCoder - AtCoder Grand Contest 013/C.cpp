#include<bits/stdc++.h>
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
constexpr int N=1e5+5;
int n,l,t,a[N];
struct node{int x,op;}e[N];
inline void solve() {
    cin>>n>>l>>t;
    for (int i=0;i<n;i++)cin>>e[i].x>>e[i].op;
    for (int i=0;i<n;i++) {
        if (e[i].op==1)a[i]=(e[i].x+t)%l;
        else a[i]=((e[i].x-t)%l+l)%l;
    }
    sort(a,a+n);
    int sum=0;
    for (int i=0;i<n;i++) {
        if (e[i].op==1) {
            int s=e[i].x+t;
            sum+=s/l;
        }
        else {
            int s=(l-1-e[i].x)+t;
            sum-=s/l;
        }
    }
    sum=(sum%n+n)%n;
    for (int i=sum;i<n;i++)cout<<a[i]<<endl;
    for (int i=0;i<sum;i++)cout<<a[i]<<endl;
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