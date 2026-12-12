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
inline int MOD(int a){return (a%mod+mod)%mod;}
inline int add(int a,int b){return (MOD(a)+MOD(b))%mod;}
inline int red(int a,int b){return (MOD(a)-MOD(b)+mod)%mod;}
inline int mul(int a,int b){return MOD(a)*MOD(b)%mod;}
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
int n,m,a[N],b[N];
struct toget{int thi,id;}toge[N];
struct node{int d,t;}node[N];
bool cmp(toget at,toget bt) {
    return at.thi<bt.thi;
}
bool ck(int x) {
    for (int i=1;i<=n;i++) {
        b[i]=a[i];
        toge[i].thi=0;
        toge[i].id=i;
    }
    for (int i=1;i<=m;i++)
        if (node[i].d<=x)
            toge[node[i].t].thi=max(toge[node[i].t].thi,node[i].d);
    sort(toge+1,toge+n+1,cmp);
    int sum=0;
    for (int i=1;i<=n;i++) {
        int dt=toge[i].thi-sum;
        int xt=min(dt,b[toge[i].id]);
        sum+=xt;b[toge[i].id]-=xt;
    }
    int dt=x-sum;
    for (int i=1;i<=n;i++) {
        if (dt<b[i]*2)return false;
        dt-=b[i]*2;
    }
    return true;
}
inline void solve() {
    cin>>n>>m;
    for (int i=1;i<=n;i++)cin>>a[i];
    for (int i=1;i<=m;i++)cin>>node[i].d>>node[i].t;
    // cout<<ck(20)<<endl;
    int l=1,r=(int)4e5+5;
    while (l<r) {
        int mid=(l+r)/2;
        if (!ck(mid))l=mid+1;
        else r=mid;
    }
    cout<<l<<endl;
}
/*
dp+容斥?
abcd
cadb
abcde
bdace
abcdef
bdface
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