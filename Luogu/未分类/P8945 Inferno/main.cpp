#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
inline int read(){
    int x=0,f=1;
    char ch=char(getchar());
    while(ch<'0'||ch>'9')
    {
        if(ch=='-')
            f=-1;
        ch=char(getchar());
    }
    while(ch>='0' && ch<='9')
        x=x*10+ch-'0',ch=char(getchar());
    return x*f;
}
inline void write(int x){
    if(x<0)
        putchar('-'),x=-x;
    if(x>9)
        write(x/10);
    putchar(char(x%10+'0'));
}
constexpr int N=1e7+5;
int n,k,a[N],sum_0[N],sum_1[N],pos[N],sum;
int sum_mn_0[N];
deque<int> q,p;
inline void solve() {
    n=read();k=read();
    for (int i=1;i<=n;i++) {
        a[i]=read();
        if (a[i]) {
            sum_0[i]=sum_0[i-1]+a[i];
            sum_1[i]=sum_1[i-1]+a[i];
        }
        else {
            pos[++sum]=i;
            sum_0[i]=sum_0[i-1]-1;
            sum_1[i]=sum_1[i-1]+1;
        }
        sum_mn_0[i]=min(sum_mn_0[i-1],sum_0[i]);
    }
    int id=0,ans=0,r=0;
    for (int i=1;i<=n;i++) {
        while (id<sum&&pos[id+1]<=i)id++;
        if (!id) {
            ans=min(ans,sum_0[i]-sum_mn_0[i]);
            continue;
        }
        int pos_=pos[max(id-k+1,1ll)];
        while (!q.empty()&&q.front()<pos_)q.pop_front();
        while (r<i) {
            r++;
            while (!q.empty()&&sum_1[q.back()]>sum_1[r])q.pop_back();
            q.push_back(r);
        }
        ans=max({ans,sum_1[i]-sum_1[q.front()],sum_1[i]-sum_1[pos_-1]+sum_0[pos_-1]-sum_mn_0[pos_-1]});
        /*sum_1[i]-min(sum_1[i]...sum_1[pos-1])*/
        /*sum_1[i]-sum_1[pos-1]+sum_2[pos-1]-min(sum_2[0]...sum_2[pos-1])*/
    }
    write(ans);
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