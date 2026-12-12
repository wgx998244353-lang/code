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
constexpr int N=5e5+5;
int m,k,n,s,sum[N],a[N],num[N],R[N];
vector<int>vt;
inline void solve() {
    cin>>m>>k>>n>>s;
    for (int i=1;i<=m;i++)cin>>a[i];
    int cnt=0;
    for (int i=1;i<=s;i++) {
        int b;
        cin>>b;
        if (!sum[b])cnt++;
        sum[b]++;
    }
    int l=1,r=0;
    while (l<=m) {
        if (l!=1) {
            if (num[a[l-1]]==sum[a[l-1]])cnt++;
            num[a[l-1]]--;
        }
        while (r<m&&cnt) {
            r++;
            num[a[r]]++;
            if (num[a[r]]==sum[a[r]])cnt--;
        }
        if (!cnt)R[l]=r;
        else R[l]=-1;
        l=l+1;
    }
    for (int i=1;i<=m;i++)num[a[i]]=0;
    int ans=1e18;
    // for (int i=1;i<=m;i++)cout<<R[i]<<" ";
    // cout<<endl;
    for (int i=1;i<=m;i++) {
        if (R[i]==-1)break;
        int len=R[i]-i+1;
        ans=min(ans,(i-1)%k+max(0ll,len-k));
    }
    if (m-ans<n*k) {
        cout<<"-1"<<endl;
        return;
    }
    for (int i=1;i<=m;i++) {
        if (R[i]==-1)break;
        int len=R[i]-i+1;
        if (ans==(i-1)%k+max(0ll,len-k)) {
            cout<<ans<<endl;
            for (int j=1;j<=(i-1)%k;j++)cout<<j<<" ";
            for (int j=i;j<=R[i];j++)num[a[j]]++;
            int sd=R[i]-i+1;
            for (int j=i;j<=R[i];j++)
                if (sd>k&&num[a[j]]>sum[a[j]]) {
                    cout<<j<<" ";
                    num[a[j]]--;
                    sd--;
                }
            cout<<endl;
            exit(0);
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
    // T=read();
    while (T--){solve();}
    return 0;
}