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
int n,d[26],t1;
struct node{int x,num;}e[51];
string s;
inline void solve() {
    t1=0;
    for (int i=0;i<26;i++)d[i]=0;
    cin>>s;
    n=(int)s.size();
    s=" "+s;
    int sum=0;
    for (int i=1;i<=n;i++) {
        if (!d[s[i]-'a'])sum++;
        d[s[i]-'a']++;
    }
    if (sum==1) {
        for (int i=1;i<=n;i++)cout<<s[i];
        cout<<endl;
        return;
    }
    if (sum==2) {
        for (int i=1;i<26;i++)
            if (d[i]&&d[i-1]) {
                cout<<"No answer"<<endl;
                return;
            }
        for (int i=1;i<=n;i++)cout<<s[i];
        cout<<endl;
        return;
    }
    if (sum==3) {
        for (int i=2;i<26;i++)
            if (d[i]&&d[i-1]&&d[i-2]) {
                cout<<"No answer"<<endl;
                return;
            }
        for (int i=0;i<26;i++)
            if (d[i])e[++t1]={i,d[i]};
        if (e[1].x+1==e[2].x) {
            for (int i=1;i<=e[1].num;i++)cout<<char('a'+e[1].x);
            for (int i=1;i<=e[3].num;i++)cout<<char('a'+e[3].x);
            for (int i=1;i<=e[2].num;i++)cout<<char('a'+e[2].x);
            cout<<endl;
        }
        else if (e[2].x+1==e[3].x) {
            for (int i=1;i<=e[2].num;i++)cout<<char('a'+e[2].x);
            for (int i=1;i<=e[1].num;i++)cout<<char('a'+e[1].x);
            for (int i=1;i<=e[3].num;i++)cout<<char('a'+e[3].x);
            cout<<endl;
        }
        else {
            for (int i=1;i<=n;i++)cout<<s[i];
            cout<<endl;
        }
        return;
    }
    for (int i=0;i<26;i++)
        if (d[i])e[++t1]={i,d[i]};
    for (int i=2;i<=t1;i+=2)
        for (int j=1;j<=e[i].num;j++)
            cout<<char('a'+e[i].x);
    for (int i=1;i<=t1;i+=2)
        for (int j=1;j<=e[i].num;j++)
            cout<<char('a'+e[i].x);
    cout<<endl;
}
/*
dp+容斥?
abcd
cadb
abcde
bdace
abcdef
bdface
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