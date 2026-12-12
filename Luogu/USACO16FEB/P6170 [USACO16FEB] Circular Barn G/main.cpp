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
constexpr int N=1e5+5;
int n,a[N],b[N],c[N];
multiset<int>st;
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++)cin>>a[i];
    for (int i=1;i<=n;i++) {
        a[i]--;
        b[i]=b[i-1]+a[i];
    }
    for (int i=1;i<=n;i++)st.insert(b[i]);
    auto it=st.begin();
    if ((*it)>=0) {
        int ans=0;
        queue<int>q;
        for (int i=1;i<=n;i++) {
            a[i]++;
            while (a[i]) {
                q.push(i);
                a[i]--;
            }
            ans+=(i-q.front())*(i-q.front());
            q.pop();
        }
        cout<<ans<<endl;
        return;
    }
    int s=0;
    for (int i=1;i<=n;i++) {
        s+=a[i];
        st.erase(st.find(b[i]));
        b[i]=(b[n]-b[i])+a[i];
        st.insert(s+b[i]);
        it=st.begin();
        if ((*it)-s>=0) {
            // cout<<i<<endl;
            // for (int j=1;j<=n;j++)cout<<a[j]<<" ";
            // cout<<endl;
            for (int j=1;j<=n;j++)c[j]=a[j];
            for (int j=i+1;j<=n;j++)a[j-i]=c[j];
            for (int j=1;j<=i;j++)a[j+(n-i)]=c[j];
            // for (int j=1;j<=n;j++)cout<<a[j]<<" ";
            // cout<<endl;
            int ans=0;
            queue<int>q;
            for (int j=1;j<=n;j++) {
                a[j]++;
                while (a[j]) {
                    q.push(j);
                    a[j]--;
                }
                ans+=(j-q.front())*(j-q.front());
                q.pop();
            }
            cout<<ans<<endl;
            return;
        }
    }
}
/*
2^n-(ans_0_n)
ans_0:0...010...010...010...010...0
ans_0_i=ans_0_i-1+ans_0_i-2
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