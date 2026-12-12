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
constexpr int N=5000+5,MAX=1e18;
int n,m,a[N],b[N];
vector<pii>ans;
void work(int l,int r,int id) {
    if (l==r) {
        if (id!=1)ans.push_back({id,1});
        return;
    }
    int id_1=(id+1)%3+1,id_2=id%3+1;
    if (id_1>id_2)swap(id_1,id_2);
    int mid=(l+r)/2;
    int t1=l-1,t2=mid;
    for (int i=r;i>=l;i--)
        if (a[i]<=mid) {
            ans.push_back({id,id_1});
            b[++t1]=a[i];
        }
        else {
            ans.push_back({id,id_2});
            b[++t2]=a[i];
        }
    for (int i=l;i<=r;i++)a[i]=b[i];
    // cout<<id<<" "<<id_1<<" "<<id_2<<endl;
    work(l,mid,id_1);
    work(mid+1,r,id_2);
}
inline void solve() {
    cin>>n>>m;
    for (int i=1;i<=n;i++)cin>>a[i];
//	cout<<n<<" "<<m<<endl;
//	for(int i=1;i<=n;i++)cout<<a[i]<<" ";
//	cout<<endl;
    work(1,n,1);
    cout<<(int)ans.size()<<endl;
    for (int i=0;i<(int)ans.size();i++)
        cout<<ans[i].first<<" "<<ans[i].second<<endl;
}
/*
*/
signed main() {
    freopen("three.in","r",stdin);
    freopen("three.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}
