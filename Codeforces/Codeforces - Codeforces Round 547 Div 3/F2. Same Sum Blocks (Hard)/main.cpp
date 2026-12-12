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
constexpr int N=1500+5;
int n,a[N];
struct edge{int l,r;};
bool cmp(edge e,edge f) {
    if (e.r==f.r)return e.l<f.l;
    return e.r<f.r;
}
map<int,vector<edge>>dt;
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++) {
        cin>>a[i];
        a[i]+=a[i-1];
    }
    for (int i=1;i<=n;i++)
        for (int j=i;j<=n;j++) {
            int sum=a[j]-a[i-1];
            dt[sum].push_back({i,j});
        }
    int ans=0;
    for (auto [a,vt]:dt) {
        sort(vt.begin(),vt.end(),cmp);
        int R=0,sum=0;
        for (auto [l,r]:vt)
            if (R<l) {
                R=r;
                sum++;
            }
        ans=max(ans,sum);
    }
    cout<<ans<<endl;
    for (auto [a,vt]:dt) {
        sort(vt.begin(),vt.end(),cmp);
        int R=0,sum=0;
        for (auto [l,r]:vt)
            if (R<l) {
                R=r;
                sum++;
            }
        if (sum==ans) {
            R=0;
            for (auto [l,r]:vt)
                if (R<l) {
                    R=r;
                    cout<<l<<" "<<r<<endl;
                }
            exit(0);
        }
    }
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}