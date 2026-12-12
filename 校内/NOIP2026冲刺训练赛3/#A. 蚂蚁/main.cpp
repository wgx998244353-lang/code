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
constexpr int N=1e5+5,M=5000+5;
int n,m,f[M],t1,p[N*3],inv[N*3];
struct node{int a,b,c;}E[M];
bool cmp(node et,node ft){return et.a+et.b+et.c<ft.a+ft.b+ft.c;}
int C(int n_,int m_) {
    if (n_<0||m_<0||m_>n_)return 0;
    return mul(mul(p[n_],inv[n_-m_]),inv[m_]);
}
int get_ans(int a,int b,int c) {
    if (a<0||b<0||c<0)return 0;
    int sum=a+b+c;
    // cout<<a<<" "<<b<<" "<<c<<endl;
    // cout<<mul(C(sum,a),C(sum-a,b))<<endl;
    return mul(C(sum,a),C(sum-a,b));
}
inline void solve() {
    cin>>n>>m;
    inv[0]=p[0]=1;
    for (int i=1;i<=n*3;i++)p[i]=mul(p[i-1],i);
    inv[n*3]=qpow(p[n*3],mod-2);
    for (int i=n*3-1;i>=1;i--)inv[i]=mul(inv[i+1],i+1);
    for (int i=1;i<=m;i++) {
        node in;
        cin>>in.a>>in.b>>in.c;
        if (in.a>n||in.b>n||in.c>n)continue;
        E[++t1]=in;
    }
    E[++t1]={n,n,n};
    sort(E+1,E+t1+1,cmp);
    for (int i=1;i<=t1;i++) {
        f[i]=get_ans(E[i].a,E[i].b,E[i].c);
        // cout<<"ans:"<<i<<" "<<f[i]<<endl;
        for (int j=1;j<i;j++)
            f[i]=red(f[i],mul(f[j],get_ans(E[i].a-E[j].a,E[i].b-E[j].b,E[i].c-E[j].c)));
    }
    cout<<f[t1]<<endl;
}
/*
*/
signed main() {
    freopen("a.in","r",stdin);
    freopen("a.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}
