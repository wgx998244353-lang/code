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
int n,a[N],id[N];
vector<pii>vt;
void work(int id_1,int id_2) {
    vt.push_back({id_1,id_2});
    swap(a[id_1],a[id_2]);
    id[a[id_1]]=id_1;
    id[a[id_2]]=id_2;
    return;
    cout<<id_1<<" "<<id_2<<endl;
    for (int i=1;i<=n;i++) {
        cout<<a[i]<<" ";
    }
    cout<<endl;
    if (2*abs(id_1-id_2)<n) {
        cout<<"No"<<endl;
        exit(0);
    }
}
/*
1 7
3 9
4 10
10 6
4 10
8 3
10 4
*/
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++) {
        cin>>a[i];
        id[a[i]]=i;
    }
    for (int i=1;i<=n;i++) {
        if (id[i]==i)continue;
        if (2*abs(i-id[i])>=n)work(i,id[i]);
        else {
            if (id[i]<=n/2) {
                int x=i,y=id[i],z=n;
                work(y,z);
                work(x,z);
                work(y,z);
            }
            else {
                if (i<=n/2) {
                    int L=1,x=i,y=id[i],R=n;
                    work(L,y);
                    work(x,R);
                    work(L,R);
                    work(L,y);
                    work(x,R);
                }
                else {
                    int x=1,y=i,z=id[i];
                    work(x,z);
                    work(x,y);
                    work(x,z);
                }
            }
        }
    }
    cout<<(int)vt.size()<<endl;
    for (int i=0;i<(int)vt.size();i++)cout<<vt[i].first<<" "<<vt[i].second<<endl;
}
/*

*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // T=read();
    while (T--){solve();}
    return 0;
}