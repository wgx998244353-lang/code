#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=998244353;
inline int read(){int x=0,f=1;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();return x*f;}
constexpr int N=1e5+5,M=(1ll<<14)+5,M_=(1ll<<7)+5;
int n,a[N],L[N],R[N];
struct node{
    int ans_big[M_][M_],ans_sma[M_][M_],ans[M];
    void modify(int x,int val){
        ans[x]+=val;
        int hi=x>>7,lo=x&127;
        for(int i=0;i<(1<<7);i++){
            if((i&lo)==lo)ans_big[hi][i]+=val;
            if((i&lo)==i)ans_sma[hi][i]+=val;
        }
    }
    int query(int x){
        int hi=x>>7,lo=x&127;
        int sub=0,sup=0;
        for(int i=0;i<(1<<7);i++){
            if((i&hi)==i)sub+=ans_big[i][lo];
            if((i&hi)==hi)sup+=ans_sma[i][lo];
        }
        return sub+sup-ans[x];
    }
}ds;
long long get_ans(int l,int r){
    if(l==r)return 0;
    int mid=(l+r)/2,mx=0,p=0;
    long long ans=(get_ans(l,mid)+get_ans(mid+1,r))%mod;
    mx=0;
    for(int i=mid;i>=l;i--){mx=max(mx,a[i]);L[i]=mx;}
    mx=0;
    for(int i=mid+1;i<=r;i++){mx=max(mx,a[i]);R[i]=mx;}
    p=mid;
    for(int i=mid;i>=l;i--){
        while(p<r&&R[p+1]<=L[i]){p++;ds.modify(a[p],1);}
        ans=(ans+1LL*L[i]*ds.query(a[i]))%mod;
    }
    for(int i=mid+1;i<=p;i++)ds.modify(a[i],-1);
    p=mid+1;
    for(int i=mid+1;i<=r;i++){
        while(p>l&&L[p-1]<R[i]){p--;ds.modify(a[p],1);}
        ans=(ans+1LL*R[i]*ds.query(a[i]))%mod;
    }
    for(int i=p;i<=mid;i++)ds.modify(a[i],-1);
    return ans;
}
int main(){cin>>n;for(int i=1;i<=n;i++)cin>>a[i];cout<<get_ans(1,n)%mod<<endl;}
