#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=1e9+7;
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
int n,m,k,a[N],t1,b[N],id[N],rk[N],len;
bool ck(int x) {
    int sum=0;
    t1=0;
    for (int i=1;i<=n;i++) {
        if (a[i]>x)continue;
        int j=i;
        while (j<n&&a[j+1]<=x)j++;
        if (i==1||j==n)sum+=j-i+1;
        else b[++t1]=j-i+1;
        i=j;
    }
    sort(b+1,b+t1+1,greater<>());
    for (int i=1;i<=min(t1,k-2);i++)sum+=b[i];
    if (sum>=m-k+1)return true;
    return false;
}
bool cmp(int id_1,int id_2){return a[id_1]<a[id_2];}
bool cp1(int id_1,int id_2) {
    return pii{rk[id_1],rk[id_1+len-(1ll<<(int)log2(len))]}<pii{rk[id_2],rk[id_2+len-(1ll<<(int)log2(len))]};
}
pair<pii,int>tmp[N];
void build() {
    for (int i=1;i<=n;i++)id[i]=i;
    sort(id+1,id+n+1,cmp);
    int iq=0;
    for (int i=1;i<=n;i++) {
        if (i!=1&&a[id[i]]!=a[id[i-1]])iq++;
        rk[id[i]]=iq;
    }
    int sum=(int)log2(len);
    for (int i=0;i<sum;i++) {
        int h=(1ll<<i);
        for (int j=1;j<=n;j++)
            tmp[j]={{rk[j],(j+h<=n?rk[j+h]:0)},j};
        sort(tmp+1,tmp+n+1);
        iq=0;
        for (int j=1;j<=n;j++) {
            if (j!=1&&tmp[j].first!=tmp[j-1].first)iq++;
            rk[tmp[j].second]=iq;
        }
    }
}
bool chk(int x) {
    pii it={rk[x],rk[x+len-(1ll<<(int)log2(len))]};
    int sum=0,i=1;
    while (i<=n){
        if (i+len-1<=n&&pii{rk[i],rk[i+len-(1ll<<(int)log2(len))]}<=it)i+=len;
        else if (i+len-2<=n)i+=len-1;
        else i=n+1;
        sum++;
        if (sum>m)return false;
    }
    return true;
}
inline void solve() {
    cin>>n>>m>>k;
    for (int i=1;i<=n;i++) {
        char c;
        cin>>c;
        a[i]=c-'0';
    }
    if (n==m) {
        sort(a+1,a+n+1,greater<>());
        cout<<a[k]<<endl;
        return;
    }
    if (k>=2) {
        int ans=0;
        for (int i=1;i<=9;i++)
            if (ck(i)) {
                ans=i;
                break;
            }
        cout<<ans<<endl;
        return;
    }
    len=(n-1)/m+1;
    if (len==1) {
        int ans=0;
        for (int i=1;i<=n;i++)ans=max(ans,a[i]);
        cout<<ans<<endl;
        return;
    }
    build();
    int sum=n-len+1;
    for (int i=1;i<=sum;i++)id[i]=i;
    sort(id+1,id+sum+1,cp1);
    int l=1,r=sum;
    while (l<r) {
        int mid=(l+r)/2;
        if (!chk(id[mid]))l=mid+1;
        else r=mid;
    }
    for (int i=id[l];i<=id[l]+len-1;i++)cout<<a[i];
    cout<<endl;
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