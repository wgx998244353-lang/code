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
constexpr int N=5000+5;
int n,k,a[N],C[N][N],R[N],b[N],d[N];
inline void solve() {
    n=read();k=read();
    for (int i=1;i<=n;i++) {
        char c;
        cin>>c;
        a[i]=c-'0';
        b[i]=b[i-1]+a[i];
    }
    a[n+1]=1;
    for (int i=0;i<=n;i++)C[i][0]=1;
    for (int i=1;i<=n;i++) {
        for (int j=1;j<=n;j++) {
            C[i][j]=add(C[i-1][j],C[i-1][j-1]);
        }
    }
    for (int i=1;i<=n;i++) {
        if (i==1||a[i-1]) {
            int dt=0,id=n+1;
            for (int j=i;j<=n+1;j++) {
                dt+=a[j];
                if (dt==k+1) {
                    id=j-1;
                    break;
                }
            }
            if (id!=n+1)R[i]=id;
        }
    }
    int ans=1;
    for (int i=1;i<=n;i++) {
        if (!R[i])continue;
        ans=add(ans,red(C[R[i]-i+1][k],1));
        for (int j=i+1;j<=n;j++) {
            if (!R[j])continue;
            if (i<=j&&j<=R[i])d[j]=max(d[j],R[i]);
        }
    }
    for (int i=1;i<=n;i++) {
        if (!d[i])continue;
        ans=red(ans,red(C[d[i]-i+1][b[d[i]]-b[i-1]],1));
    }
    write(ans);
    putchar('\n');
}
/*
20-5
011011
011110
110110
111100
*/
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}