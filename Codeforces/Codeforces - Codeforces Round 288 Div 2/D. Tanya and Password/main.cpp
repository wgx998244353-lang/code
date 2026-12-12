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
constexpr int N=2e5+5;
int n,rd[N],cd[N],f[N],d[N],t1;
vector<int> e[N];
void dfs(int u){
    int len=e[u].size();
    //	cout<<u<<" "<<len<<endl;
    while(f[u]<len){
        int v=e[u][f[u]];
        f[u]++;
        dfs(v);
        d[++t1]=v;
    }
}
char hr(int x) {
    if (0<=x&&x<26)return x+'a';
    else if (26<=x&&x<52)return (x-26)+'A';
    return (x-52)+'0';
}
int pt(char x) {
    if ('a'<=x&&x<='z')return x-'a';
    else if ('A'<=x&&x<='Z')return x-'A'+26;
    return x-'0'+52;
}
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++) {
        string s;
        cin>>s;
        int d=pt(s[0])*100+pt(s[1]),b=pt(s[1])*100+pt(s[2]);
        e[d].push_back(b);
        rd[b]++;cd[d]++;
    }
    int x=-1,y=0,z=0;
    for(int i=0;i<=6161;i++){
        if(cd[i]!=rd[i])y++;
        if(cd[i]==rd[i]+1){
            x=i;
            z++;
        }
    }
    if(!((z==1&&y==2)||y==0)){
        cout<<"NO"<<endl;
        return;
    }
    if(x==-1)
        for(int i=0;i<=6161;i++)
            if(cd[i]){
                x=i;
                break;
            }
    dfs(x);
    if(t1!=n){
        cout<<"NO"<<endl;
        return;
    }
    d[++t1]=x;
    cout<<"YES"<<endl;
    cout<<hr(d[t1]/100)<<hr(d[t1]%100);
    for(int i=t1-1;i>=1;i--) {cout<<hr(d[i]%100);}
    cout<<endl;
}
/*
0<=a_i+a_j
a_i-(-a_j)>=0
0>=-a_i+(-a_j)
0>=a_j-a_i

0>a_i+a_j
-1>=a_i+a_j
-1>=a_i-(-a_j)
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