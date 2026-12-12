#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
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
constexpr int N=1e5+5;
int n,m,a[N],b[N];
struct Hash{
    int hash[N],p,mod,P[N];
    inline int add(int a,int b){return (a+b)%mod;}
    inline int red(int a,int b){return (a-b+mod)%mod;}
    inline int mul(int a,int b){return (a%mod)*(b%mod)%mod;}
    inline int ans(int l,int r) {return red(hash[r],mul(P[r-l+1],hash[l-1]));}
    inline void init_p(int n) {
        P[0]=1;
        for (int i=1;i<=n;i++)
            P[i]=mul(P[i-1],p);
    }
    inline void init_hash(int n,int a[]) {
        for (int i=1;i<=n;i++)
            hash[i]=add(mul(hash[i-1],p),a[i]);
    }
}fr_a_1,fr_a_2,fr_b_1,fr_b_2,ba_a_1,ba_a_2,ba_b_1,ba_b_2;
unordered_map<int,bool>mp;
int t1;
struct edge{int a,b;}e[N];
bool cmp(edge e,edge f) {
    if (e.a==f.a)return e.b<f.b;
    return e.a<f.a;
}
bool ck(int x) {
    if (x==0)return true;
    t1=0;
    for (int l=1;l+x-1<=n;l++) {
        int r=l+x-1;
        int val_1=fr_a_1.red(fr_a_1.ans(l,r),ba_a_1.ans(n-r+1,n-l+1));
        int val_2=fr_a_2.red(fr_a_2.ans(l,r),ba_a_2.ans(n-r+1,n-l+1));
        e[++t1]={val_1,val_2};
    }
    sort(e+1,e+t1+1,cmp);
    for (int l=1;l+x-1<=m;l++) {
        int r=l+x-1;
        int val_1=fr_b_1.red(ba_b_1.ans(m-r+1,m-l+1),fr_b_1.ans(l,r));
        int val_2=fr_b_2.red(ba_b_2.ans(m-r+1,m-l+1),fr_b_2.ans(l,r));
        int L=1,R=t1;
        while (L<R) {
            int mid=(L+R)/2;
            if ((e[mid].a<val_1||(e[mid].a==val_1&&e[mid].b<val_2)))L=mid+1;
            else R=mid;
        }
        if (e[L].a==val_1&&e[L].b==val_2)return true;
    }
    return false;
}
int work1() {
    int dt=min(n,m);
    int l=0,r=dt/2;
    while (l<=r) {
        int mid=(l+r)/2;
        if (ck(mid*2))l=mid+1;
        else r=mid-1;
    }
    return r*2;
}
int work2() {
    int dt=min(n,m);
    int l=0,r=(dt-1)/2;
    while (l<=r) {
        int mid=(l+r)/2;
        if (ck(mid*2+1))l=mid+1;
        else r=mid-1;
    }
    return r*2+1;
}
inline void solve() {
    cin>>n>>m;
    for (int i=1;i<=n;i++)cin>>a[i];
    for (int i=1;i<=m;i++)cin>>b[i];
    fr_a_1.p=131;fr_a_1.mod=1452345229;
    ba_a_1.p=131;ba_a_1.mod=1452345229;
    fr_b_1.p=131;fr_b_1.mod=1452345229;
    ba_b_1.p=131;ba_b_1.mod=1452345229;
    fr_a_2.p=127;fr_a_2.mod=999999929;
    ba_a_2.p=127;ba_a_2.mod=999999929;
    fr_b_2.p=127;fr_b_2.mod=999999929;
    ba_b_2.p=127;ba_b_2.mod=999999929;
    fr_a_1.init_hash(n,a);
    fr_a_1.init_p(n);
    fr_a_2.init_hash(n,a);
    fr_a_2.init_p(n);
    fr_b_1.init_hash(m,b);
    fr_b_1.init_p(m);
    fr_b_2.init_hash(m,b);
    fr_b_2.init_p(m);
    for (int i=1;i<=n/2;i++)swap(a[i],a[n-i+1]);
    for (int i=1;i<=m/2;i++)swap(b[i],b[m-i+1]);
    ba_a_1.init_hash(n,a);
    ba_a_1.init_p(n);
    ba_a_2.init_hash(n,a);
    ba_a_2.init_p(n);
    ba_b_1.init_hash(m,b);
    ba_b_1.init_p(m);
    ba_b_2.init_hash(m,b);
    ba_b_2.init_p(m);
    cout<<max(work1(),work2())<<endl;
}
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}