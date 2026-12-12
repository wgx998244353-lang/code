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
int n,t1,t2,t3;
struct edge{int x,y,op;}e[N],f[N];
bool cmp(edge e,edge f) {
	int dt=e.op*(int)1e18,bt=f.op*(int)1e18;
	if (dt==0&&bt==0) {
		int op_1=1,op_2=1;
		if (e.x<0)op_1=-1;
		if (f.x<0)op_2=-1;
		if (e.y==0||f.y==0)return e.x*e.y<f.x*f.y;
		return e.y*abs(f.x)*op_1<f.y*abs(e.x)*op_2;
	}
	return dt<bt;
}
inline void solve() {
	cin>>n;
	t1=t2=0;
	for (int i=1;i<=n;i++) {
		int x,y;
		cin>>x>>y;
		if (x>0)e[++t1]={x,y,0};
		else if (x<0)f[++t2]={x,y,0};
		else {
			if (y<0)f[++t2]={x,y,1};
			else e[++t1]={x,y,1};
		}
	}
	sort(e+1,e+t1+1,cmp);
	sort(f+1,f+t2+1,cmp);
	int mx=0;
	if (t2==0) {
		cout<<t1<<endl;
		return;
	}
	for (int i=0;i<=t1;i++) {
		int dt=i,bt=t1-i;
		if (i==0&&i==t1) {
			mx=max(mx,t2);
			continue;
		}
		if (i==0) {
			int l=1,r=t2;
			while (l<=r) {
				int mid=(l+r)/2;
				if (cmp(f[mid],e[i+1]))l=mid+1;
				else r=mid-1;
			}
			if (cmp(f[1],e[i+1]))mx=max(mx,bt+r);
			else mx=max(mx,bt);
			mx=max(mx,t2);
			continue;
		}
		if (i==t1) {
			int L=1,R=t2;
			while (L<R) {
				int mid=(L+R)/2;
				if (!cmp(e[i],f[mid]))L=mid+1;
				else R=mid;
			}
			if (cmp(e[i],f[t2]))mx=max(mx,dt+(t2-L+1));
			else mx=max(mx,dt);
			mx=max(mx,t2);
			continue;
		}
		int l=1,r=t2;
		while (l<=r) {
			int mid=(l+r)/2;
			if (cmp(f[mid],e[i+1]))l=mid+1;
			else r=mid-1;
		}
		if (cmp(f[1],e[i+1]))mx=max(mx,bt+r);
		else mx=max(mx,bt);
		int L=1,R=t2;
		while (L<R) {
			int mid=(L+R)/2;
			if (!cmp(e[i],f[mid]))L=mid+1;
			else R=mid;
		}
		if (cmp(e[i],f[t2]))mx=max(mx,dt+(t2-L+1));
		else mx=max(mx,dt);
	}
	cout<<mx<<endl;
}
/*
a[i]<l
r<a[i+1]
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