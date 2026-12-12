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
constexpr int N=1e4+5;
int n,id[N];
string t,ask;
vector<int>sdt[N],new_sdt[N],bqt[26];
vector<pii>vt[4];
void work(pii xt,int x,int s) {
    int L=xt.first,R=xt.second;
    int dt=0;
    for (int i=L;i<=R;i+=s) {
        int l=i,r=min(R,i+s-1);
        vt[x].push_back({l,r});
        for (int j=l;j<=r;j++)ask[j]=char(dt+'a');
        dt=(dt+1)%26;
    }
}
void Ask(int op) {
    cout<<"? ";
    for (int i=1;i<=n;i++)cout<<ask[i];
    cout<<endl;
    cout.flush();
    string ans;
    cin>>ans;
    ans=" "+ans;
    for (int i=0;i<26;i++)bqt[i].clear();
    for (int i=1;i<=n;i++)bqt[ans[i]-'a'].push_back(i);
    if (!op) {
        for (int i=1;i<=n;i++)sdt[i]=bqt[ask[i]-'a'];
        return;
    }
    for (int i=1;i<=n;i++) {
        new_sdt[i].clear();
        for (int k=0;k<(int)sdt[i].size();k++) {
            bool flag=false;
            for (int j=0;j<(int)bqt[ask[i]-'a'].size();j++) {
                if (sdt[i][k]==bqt[ask[i]-'a'][j]) {
                    flag=true;
                    break;
                }
            }
            if (flag)new_sdt[i].push_back(sdt[i][k]);
        }
        sdt[i]=new_sdt[i];
    }
}
inline void solve() {
    cin>>t;
    n=(int)t.size();
    t=" "+t;ask=t;
    vt[0].push_back({1,n});
    for (int i=0;i<(int)vt[0].size();i++)work(vt[0][i],1,26*26);
    Ask(0);
    for (int i=0;i<(int)vt[1].size();i++)work(vt[1][i],2,26);
    Ask(1);
    for (int i=0;i<(int)vt[2].size();i++)work(vt[2][i],3,1);
    Ask(1);
    for (int i=1;i<=n;i++)
        id[i]=sdt[i][0];
    // for (int i=1;i<=n;i++)cout<<id[i]<<" ";
    // cout<<endl;
    cout<<"! ";
    for (int i=1;i<=n;i++)
        cout<<t[id[i]];
    cout<<endl;
    cout.flush();
}
/*

*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}