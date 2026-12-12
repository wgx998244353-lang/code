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
constexpr int N=(1ll<<18)+5;
int n,a[N],b[N],t1,d[N],t2,w_1[N],w_2[N];
/*
000 001 011 010 101 100 111 110
*/
void work(int l,int r,int id) {
	if (l==r)return;
	int sum_0=0,sum_1=0;
	int at=0,bt=0;
	t1=t2=0;
	for (int i=l;i<=r;i++) {
		if (a[i]&(1ll<<id)) {
			at+=sum_0;
			sum_1++;
			b[++t1]=a[i];
		}
		else{
			bt+=sum_1;
			sum_0++;
			d[++t2]=a[i];
		}
	}
	for (int i=l;i<=r;i++) {
		int is=i-l+1;
		if (is<=t1)a[i]=b[is];
		else a[i]=d[is-t1];
	}
	w_1[id]+=at;w_2[id]+=bt;
	int mid=(l+r)/2;
	work(l,mid,id-1);
	work(mid+1,r,id-1);
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	int len=-1,xt=n;
	while (xt%2==0) {
		len++;
		xt/=2;
	}
	work(1,n,len);
	int mn=0,ans=0;
	for (int i=0;i<=len;i++)mn+=w_2[i];
	for (int i=0;i<=len;i++)ans+=min(w_1[i],w_2[i]);
	cout<<min(mn,ans+1)<<endl;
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