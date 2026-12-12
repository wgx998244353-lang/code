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
constexpr int N=1e6+5;
int n,sum[2],len[N];
string s[N],t[N];
map<string,int>mp,sm;
vector<int>vt,dt,bt;
inline void solve() {
    vt.clear();dt.clear();bt.clear();
    mp.clear();sm.clear();
    sum[0]=sum[1]=0;
    cin>>n;
    for (int i=1;i<=n;i++) {
        cin>>s[i];
        len[i]=(int)s[i].size();
        t[i]=s[i];
        reverse(t[i].begin(),t[i].end());
        mp[s[i]]++;mp[t[i]]++;
    }
    if (n==1) {
        cout<<0<<endl;
        return;
    }
    for (int i=1;i<=n;i++)
        if (mp[s[i]]>2) {
            cout<<-1<<endl;
            return;
        }
    int sum_=0,ptd=0,qtd=0;
    for (int i=1;i<=n;i++) {
        if (s[i][0]!=s[i][len[i]-1])sum_++;
        else {
            if (s[i][0]=='0')ptd++;
            else qtd++;
        }
        if (mp[s[i]]==1) {
            sum[s[i][0]-'0']++;
            sum[s[i][len[i]-1]-'0']--;
            if (s[i][0]=='0'&&s[i][len[i]-1]=='1')dt.push_back(i);
            if (s[i][0]=='1'&&s[i][len[i]-1]=='0')bt.push_back(i);
            continue;
        }
        if (!sm[s[i]]) {
            sum[s[i][0]-'0']++;
            sum[s[i][len[i]-1]-'0']--;
            sm[s[i]]++;
        }
        else {
            vt.push_back(i);
            sum[t[i][0]-'0']++;
            sum[t[i][len[i]-1]-'0']--;
        }
    }
    if (sum_==0) {
        if (ptd==n||qtd==n)cout<<0<<endl;
        else cout<<-1<<endl;
        return;
    }
    if (sum[0]==0&&sum[1]==0||sum[0]==1&&sum[1]==-1||sum[0]==-1&&sum[1]==1) {
        cout<<vt.size()<<endl;
        for (int i=0;i<(int)vt.size();i++)cout<<vt[i]<<" ";
        cout<<endl;
        return;
    }
    if (sum[0]==0||sum[0]==1||sum[0]==-1) {
        cout<<-1<<endl;
        return;
    }
    int mn=1e18;
    if (sum[0]<0&&(-sum[0])%2==0) {
        int x=(-sum[0])/2;
        if (sum[1]-x*2==0&&bt.size()>=x)mn=min(mn,x);
    }
    if (sum[0]>0&&sum[0]%2==0) {
        int x=sum[0]/2;
        if (sum[1]+x*2==0&&dt.size()>=x)mn=min(mn,x);
    }
    if (sum[0]<-1&&(-1-sum[0])%2==0) {
        int x=(-1-sum[0])/2;
        if (sum[1]-x*2==1&&bt.size()>=x)mn=min(mn,x);
    }
    if (sum[0]>-1&&(sum[0]+1)%2==0) {
        int x=(sum[0]+1)/2;
        if (sum[1]+x*2==1&&dt.size()>=x)mn=min(mn,x);
    }
    if (sum[0]<1&&(1-sum[0])%2==0) {
        int x=(1-sum[0])/2;
        if (sum[1]-x*2==-1&&bt.size()>=x)mn=min(mn,x);
    }
    if (sum[0]>1&&(sum[0]-1)%2==0) {
        int x=(sum[0]-1)/2;
        if (sum[1]+x*2==-1&&dt.size()>=x)mn=min(mn,x);
    }
    if (sum[0]<0&&(-sum[0])%2==0) {
        int x=(-sum[0])/2;
        if (sum[1]-x*2==0&&bt.size()>=x&&mn==x) {
            for (int i=0;i<x;i++)vt.push_back(bt[i]);
            cout<<vt.size()<<endl;
            for (int i=0;i<vt.size();i++)cout<<vt[i]<<" ";
            cout<<endl;
            return;
        }
    }
    if (sum[0]>0&&sum[0]%2==0) {
        int x=sum[0]/2;
        if (sum[1]+x*2==0&&dt.size()>=x&&mn==x) {
            for (int i=0;i<x;i++)vt.push_back(dt[i]);
            cout<<vt.size()<<endl;
            for (int i=0;i<vt.size();i++)cout<<vt[i]<<" ";
            cout<<endl;
            return;
        }
    }
    if (sum[0]<-1&&(-1-sum[0])%2==0) {
        int x=(-1-sum[0])/2;
        if (sum[1]-x*2==1&&bt.size()>=x&&mn==x) {
            for (int i=0;i<x;i++)vt.push_back(bt[i]);
            cout<<vt.size()<<endl;
            for (int i=0;i<vt.size();i++)cout<<vt[i]<<" ";
            cout<<endl;
            return;
        }
    }
    if (sum[0]>-1&&(sum[0]+1)%2==0) {
        int x=(sum[0]+1)/2;
        if (sum[1]+x*2==1&&dt.size()>=x&&mn==x) {
            for (int i=0;i<x;i++)vt.push_back(dt[i]);
            cout<<vt.size()<<endl;
            for (int i=0;i<vt.size();i++)cout<<vt[i]<<" ";
            cout<<endl;
            return;
        }
    }
    if (sum[0]<1&&(1-sum[0])%2==0) {
        int x=(1-sum[0])/2;
        if (sum[1]-x*2==-1&&bt.size()>=x&&mn==x) {
            for (int i=0;i<x;i++)vt.push_back(bt[i]);
            cout<<vt.size()<<endl;
            for (int i=0;i<vt.size();i++)cout<<vt[i]<<" ";
            cout<<endl;
            return;
        }
    }
    if (sum[0]>1&&(sum[0]-1)%2==0) {
        int x=(sum[0]-1)/2;
        if (sum[1]+x*2==-1&&dt.size()>=x&&mn==x) {
            for (int i=0;i<x;i++)vt.push_back(dt[i]);
            cout<<vt.size()<<endl;
            for (int i=0;i<vt.size();i++)cout<<vt[i]<<" ";
            cout<<endl;
            return;
        }
    }
    cout<<-1<<endl;
}
/*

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