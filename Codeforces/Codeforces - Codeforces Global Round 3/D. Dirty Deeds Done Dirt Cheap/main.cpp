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
constexpr int N=1e6+5;
int n,t1,t2;
struct node{int a,b,id;}e[N],f[N];
bool cp1(node Fi,node Se){return Fi.a<Se.a;}
bool cp2(node Fi,node Se){return Fi.a>Se.a;}
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++) {
        int a,b;
        cin>>a>>b;
        if (a>b)e[++t1]={a,b,i};
        else f[++t2]={b,a,i};
    }
    if (t1>=t2) {
        sort(e+1,e+t1+1,cp1);
        cout<<t1<<endl;
        for (int i=1;i<=t1;i++)cout<<e[i].id<<" ";
        cout<<endl;
    }
    else {
        sort(f+1,f+t2+1,cp2);
        cout<<t2<<endl;
        for (int i=1;i<=t2;i++)cout<<f[i].id<<" ";
        cout<<endl;
    }
}
/*

*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}