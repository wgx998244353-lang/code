#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
inline int read()
{
    int x=0,f=1;
    char ch=(char)getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')
            f=-1;
        ch=(char)getchar();
    }
    while(ch>='0' && ch<='9')
        x=x*10+ch-'0',ch=(char)getchar();
    return x*f;
}
void write(int x)
{
    if(x<0)
        putchar('-'),x=-x;
    if(x>9)
        write(x/10);
    putchar((char)(x%10+'0'));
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
constexpr int N=1e5+5,B=500,M=N/B+5;
int n,m,a[N],f[M][505][505];
void add(int id,int b,int l,int r) {
    if (l>r)return;
    f[id][b][l]++;
    f[id][b][r+1]--;
}
void work(int id,int x,int y,int b) {
    if (x/b==y/b) {
        add(id,b,0,min(b-x%b,b-y%b)-1);
        add(id,b,max(b-x%b,b-y%b),b-1);
    }
    if (x/b==y/b+1) {add(id,b,b-y%b,b-x%b-1);}
    if (x/b+1==y/b) {add(id,b,b-x%b,b-y%b-1);}
}
inline void solve() {
    n=read();m=read();
    for (int i=1;i<=n;i++)a[i]=read();
    for (int i=0;i*B<=n;i++) {
        for (int j=max(1ll,i*B);j<(i+1)*B;j++)
            for (int b=1;b<=500;b++)
                work(i,a[j-1],a[j],b);
        for (int b=1;b<=500;b++)
            for (int j=1;j<b;j++)
                f[i][b][j]+=f[i][b][j-1];
    }
    int ans_=0;
    for (int i=1;i<=m;i++) {
        int l=read()^ans_,r=read()^ans_,A=read()^ans_,b=read()^ans_;
        A%=b;
        int ans=0;
        int j=l+1;
        while (j<=r) {
            while (j%B==0 && j+B-1<=r) {
                ans+=f[j/B][b][A];
                j+=B;
            }
            if (j>r)break;
            if ((a[j]+A)/b==(a[j-1]+A)/b)ans++;
            j++;
        }
        write(ans);
        putchar('\n');
        ans_=ans;
    }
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