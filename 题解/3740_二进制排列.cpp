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
constexpr int N=1e6+5;
int n,a[N];
inline void solve() {
    n=read();
    for (int i=1;i<=n;i++)a[i]=read();
    // n 为奇数：一开始没有树；n 为偶数：先把哨兵 0 放在 n+1，作为最右边的叶子。
    int s=(n%2==0);
    int extra=(n%2==1);
    int ans=1;
    for (int i=1;i<=n;i++) {
        if (a[i]==1) {
            // 新叶子可以放进 s+1 个空隙（有哨兵时最右边不能放，只有 s 个）。
            ans=ans*(s+extra)%mod;
            s++;
        } else {
            // 新峰值必须合并相邻的两棵树，需要 s>=2。
            if (s<=1) {
                ans=0;
                break;
            }
            ans=ans*(s-1)%mod;
            s--;
        }
    }
    if (s!=1)ans=0;
    write(ans);
    putchar('\n');
}
signed main() {
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}
