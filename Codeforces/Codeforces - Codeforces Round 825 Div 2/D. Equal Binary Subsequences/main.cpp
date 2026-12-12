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
constexpr int N=1e5+5;
int n,a[N*2];
vector<int>dt[2],vt;
inline void solve() {
    for (int i=0;i<2;i++)dt[i].clear();
    vt.clear();
    cin>>n;
    n*=2;
    for (int i=1;i<=n;i++) {
        char c;
        cin>>c;
        a[i]=c-'0';
    }
    for (int i=1;i<=n;i++)dt[a[i]].push_back(i);
    int sum_0=(int)dt[0].size(),sum_1=(int)dt[1].size();
    if (sum_0%2!=0||sum_1%2!=0) {
        cout<<-1<<endl;
        return;
    }
    for (int i=2;i<=n;i+=2)
        if (a[i]!=a[i-1]) {
            if (!(int)vt.size())vt.push_back(i-1);
            else if (a[vt[(int)vt.size()-1]]==a[i-1])vt.push_back(i);
            else vt.push_back(i-1);
        }
    // cout<<endl;
    if (!(int)vt.size()) {
        cout<<0<<endl;
        for (int i=1;i<=n;i+=2)cout<<i<<" ";
        cout<<endl;
        return;
    }
    if (a[vt[(int)vt.size()-1]]==a[vt[0]]) {
        cout<<-1<<endl;
        return;
    }
    cout<<(int)vt.size()<<endl;
    for (int i=0;i<(int)vt.size();i++)cout<<vt[i]<<" ";
    cout<<endl;
    for (int i=1;i<=n;i+=2)cout<<i<<" ";
    cout<<endl;
}
/*
3
1 2 5
1 3 5

100010

*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}