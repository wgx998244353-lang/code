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
int n;
string s;
inline void solve() {
    cin>>s;
    n=s.size();
    s=" "+s;
    // dp1[a][b]：左串从 a 开始、右串到 b 结束的相等子串对数。
    // dp2[k][a]：把 dp2 转置存储，表示左串在 a 结束、右串从 k 开始的相等子串对数。
    vector<vector<int32_t>> dp1(n+2,vector<int32_t>(n+2,0));
    vector<vector<int32_t>> dp2(n+2,vector<int32_t>(n+2,0));
    vector<int> nxt(n+3,0),cur(n+3,0);
    for (int i=n;i>=1;i--) {
        for (int k=i+1;k<=n;k++) {
            if (s[i]==s[k])cur[k]=nxt[k+1]+1;
            else cur[k]=0;
            int len=min(cur[k],k-i);
            if (len>0) {
                // 长度 1..len 的左串都从 i 开始，右串终点从 k 到 k+len-1。
                dp1[i][k]++;
                dp1[i][k+len]--;
                // 同一批左串终点从 i 到 i+len-1，右串从 k 开始。
                dp2[k][i]++;
                dp2[k][i+len]--;
            }
        }
        swap(cur,nxt);
    }
    for (int i=1;i<=n;i++) {
        for (int b=1;b<=n;b++)dp1[i][b]+=dp1[i][b-1];
        for (int a=1;a<=n;a++)dp2[i][a]+=dp2[i][a-1];
    }
    // 现在 dp2[i4][j1] = f[j1][i4]：
    // 第一个子串在 j1 结束、第四个子串从 i4 开始的方案数。
    // 先对 j1 做前缀，再对 i4 做后缀。
    for (int i4=1;i4<=n;i4++) {
        for (int j1=1;j1<=n;j1++) {
            int v=dp2[i4][j1]+dp2[i4][j1-1];
            if (v>=mod)v-=mod;
            dp2[i4][j1]=v;
        }
    }
    for (int j1=1;j1<=n;j1++) {
        for (int i4=n;i4>=1;i4--) {
            int v=dp2[i4][j1]+dp2[i4+1][j1];
            if (v>=mod)v-=mod;
            dp2[i4][j1]=v;
        }
    }
    long long ans=0;
    for (int j3=1;j3<=n;j3++) {
        int suf=0;
        // P[i2][j3] = dp2[j3+1][i2-1]
        for (int i2=n;i2>=1;i2--) {
            ans+=1LL*suf*dp2[j3+1][i2-1]%mod;
            if (ans>=mod)ans-=mod;
            // g[i2][j3] = sum_{k2>i2} dp1[k2][j3]
            suf+=dp1[i2][j3];
        }
    }
    write(ans%mod);
    putchar('\n');
}
signed main() {
    freopen("ppap.in","r",stdin);
    freopen("ppap.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}
