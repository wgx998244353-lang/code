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
constexpr int N=64+5;
int n,k;
bool flag;
void ans(int l,int r) {
    if (l==r) {
        cout<<"! "<<l<<endl;
        return;
    }
    int mid=(l+r)/2;
    cout<<"? "<<mid-l+1<<" "<<mid-l+1<<endl;
    for (int i=l;i<=mid;i++) {cout<<i<<" ";}
    cout<<endl;
    for (int i=1;i<=mid-l+1;i++) {cout<<i<<" ";}
    cout<<endl;
    string out;
    cin>>out;
    if (out!="EQUAL")ans(l,mid);
    else ans(mid+1,r);
}
void ask(int l,int r) {
    int len=r-l+1;
    int L=r+1,R=L+len-1;
    if (R>n) {
        flag=true;
        ans(L,n);
        return;
    }
    cout<<"? "<<len<<" "<<len<<endl;
    for (int i=l;i<=r;i++)cout<<i<<" ";
    cout<<endl;
    for (int i=L;i<=R;i++)cout<<i<<" ";
    cout<<endl;
    string out;
    cin>>out;
    if (out!="EQUAL") {
        flag=true;
        ans(L,R);
        return;
    }
    ask(l,R);
    if (flag==true) {return;}
}
random_device rd;
unsigned int seed=rd();
mt19937 gen(seed);
inline void solve() {
    cin>>n>>k;
    flag=false;
    uniform_int_distribution<int>rnd(2,n);
    for (int i=1;i<=30;i++) {
        int id=rnd(gen);
        cout<<"? 1 1"<<endl;
        cout<<"1"<<endl;
        cout<<id<<endl;
        string out;
        cin>>out;
        if (out=="SECOND") {
            cout<<"! 1"<<endl;
            return;
        }
    }
    flag=false;
    ask(1,1);
}
/*
2 1
01
*/
signed main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);
    // cout.tie(nullptr);
    int T=1;
    cin>>T;
    while (T--){solve();}
    return 0;
}