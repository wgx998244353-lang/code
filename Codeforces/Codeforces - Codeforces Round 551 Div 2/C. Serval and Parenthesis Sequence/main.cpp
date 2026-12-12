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
int n;
string s;
inline void solve() {
    cin>>n>>s;
    if (n%2!=0) {
        cout<<":("<<endl;
        return;
    }
    s=" "+s;
    int a=0,b=0;
    for (int i=1;i<=n;i++) {
        if (s[i]=='(')a++;
        if (s[i]==')')b++;
    }
    a=n/2-a;
    b=n/2-b;
    if (a<0||b<0) {
        cout<<":("<<endl;
        return;
    }
    for (int i=1;i<=n;i++) {
        if (s[i]!='?')continue;
        if (a) {
            s[i]='(';
            a--;
        }
        else s[i]=')';
    }
    int dt=0;
    for (int i=1;i<=n;i++) {
        if (s[i]=='(')dt++;
        else dt--;
        if (i!=n&&dt==0) {
            cout<<":("<<endl;
            return;
        }
        if (dt<0) {
            cout<<":("<<endl;
            return;
        }
    }
    if (dt)cout<<":("<<endl;
    else {
        for (int i=1;i<=n;i++)
            cout<<s[i];
        cout<<endl;
    }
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