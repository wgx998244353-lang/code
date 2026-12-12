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
constexpr int H=1<<7;
constexpr int B=1<<14;
constexpr int N=1e5+5;
struct CSet {
    // sub[hi][lo]：插入 y 时，对所有 lo'⊇lo 加一；
    // 查询 x 时枚举 hi'⊆hi，得到 y⊆x 的数量。
    int32_t sub[H][H];
    // sup[hi][lo]：插入 y 时，对所有 lo'⊆lo 加一；
    // 查询 x 时枚举 hi'⊇hi，得到 y⊇x 的数量。
    int32_t sup[H][H];
    int32_t freq[B];
    int32_t vs[H][H],vp[H][H],vf[B];
    int tag=0;
    inline void reset() {
        tag++;
    }
    inline void add(int x) {
        int hi=x>>7,lo=x&127;
        for (int s=lo;;s=(s+1)|lo) {
            if (vs[hi][s]!=tag) {
                vs[hi][s]=tag;
                sub[hi][s]=0;
            }
            sub[hi][s]++;
            if (s==127)break;
        }
        for (int s=lo;;s=(s-1)&lo) {
            if (vp[hi][s]!=tag) {
                vp[hi][s]=tag;
                sup[hi][s]=0;
            }
            sup[hi][s]++;
            if (s==0)break;
        }
        if (vf[x]!=tag) {
            vf[x]=tag;
            freq[x]=0;
        }
        freq[x]++;
    }
    inline int query(int x) {
        int hi=x>>7,lo=x&127,res=0;
        for (int h=hi;;h=(h-1)&hi) {
            if (vs[h][lo]==tag)res+=sub[h][lo];
            if (h==0)break;
        }
        for (int h=hi;;h=(h+1)|hi) {
            if (vp[h][lo]==tag)res+=sup[h][lo];
            if (h==127)break;
        }
        if (vf[x]==tag)res-=freq[x];
        return res;
    }
}ds;
int n,a[N],lm[N],rm[N];
long long divide(int l,int r) {
    if (l>=r)return 0;
    int mid=(l+r)>>1;
    long long ans=(divide(l,mid)+divide(mid+1,r))%mod;
    int mx=0;
    for (int i=mid;i>=l;i--) {
        mx=max(mx,a[i]);
        lm[i]=mx;
    }
    mx=0;
    for (int j=mid+1;j<=r;j++) {
        mx=max(mx,a[j]);
        rm[j]=mx;
    }
    // 情况一：最大值在左半边，L_i >= R_j。
    ds.reset();
    int p=mid+1;
    for (int i=mid;i>=l;i--) {
        while (p<=r&&rm[p]<=lm[i]) {
            ds.add(a[p]);
            p++;
        }
        ans=(ans+1LL*lm[i]*ds.query(a[i]))%mod;
    }
    // 情况二：最大值在右半边，L_i < R_j。
    ds.reset();
    p=mid;
    for (int j=mid+1;j<=r;j++) {
        while (p>=l&&lm[p]<rm[j]) {
            ds.add(a[p]);
            p--;
        }
        ans=(ans+1LL*rm[j]*ds.query(a[j]))%mod;
    }
    return ans;
}
inline void solve() {
    n=read();
    for (int i=1;i<=n;i++)a[i]=read();
    write(divide(1,n)%mod);
    putchar('\n');
}
signed main() {
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}
