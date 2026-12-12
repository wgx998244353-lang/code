#include<bits/stdc++.h>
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
constexpr int N=1e5+5,M=(1ll<<14)+5,M_=(1ll<<7)+5;
int n,a[N],L[N],R[N];
struct node{
	int ans_big[M_][M_],ans_sma[M_][M_],ans[M];
	void modify(int x,int val){
		ans[x]+=val;
		int Fi=x>>7,Se=x&Fi;
		for(int i=0;i<(1ll<<7);i++){
			if(i&Se==Se)ans_big[Fi][i]+=val;
			if(i&Se==i)ans_sma[Fi][i]+=val;
		}
	}
	int query(int x){
		int Fi=x>>7,Se=x&Fi;
		int ans_b=0,ans_s=0;
		for(int i=0;i<(1ll<<7);i++){
			if(i&Fi==Fi)ans_s+=ans_big[i][Se];
			if(i&Fi==i)ans_b+=ans_sma[i][Se];
		}
		return ans_b+ans_s-ans[x];
	}
}node;
int get_ans(int l,int r){
	if(l==r)return 0;
	int mid=(l+r)/2,mx=0,p=0;
	int ans=get_ans(l,mid)+get_ans(mid+1,r);
	mx=0;
	for(int i=mid;i>=l;i--){
		mx=max(mx,a[i]);
		L[i]=mx;
	}
	mx=0;
	for(int i=mid+1;i<=r;i++){
		mx=max(mx,a[i]);
		R[i]=mx;
	}
	p=mid;
	for(int i=mid;i>=l;i--){
		while(p<r&&R[p+1]<=L[i]){
			p++;
			node.modify(a[p],1);
		}
		ans+=L[i]*node.query(a[i]);
	}
	for(int i=mid+1;i<=p;i++)node.modify(a[i],-1);
	p=mid+1;
	for(int i=mid+1;i<=r;i++){
		while(p>l&&L[p-1]<=R[i]){
			p--;
			node.modify(a[p],1);
		}
		ans+=R[i]*node.query(a[i]);
	}
	for(int i=p;i<=mid;i++)node.modify(a[i],-1);
	return ans;
}
inline void solve() {
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	cout<<get_ans(1,n)<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
//	cin>>T;
	while (T--){solve();}
	return 0;
}
