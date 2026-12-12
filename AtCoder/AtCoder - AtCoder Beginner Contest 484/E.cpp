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
int n,L,R,a[N],ans_,t1,ans[N*3];
struct edge{int s,op,id;}et[N*3];
struct node{int s,op;};
vector<node>vt[N];
bool cmp(edge e,edge f){return e.s<f.s;}
int lowbit(int x){return x&-x;}
void modify(int x,int s) {
	while (x<=n*3+5) {
		ans[x]+=s;
		x+=lowbit(x);
	}
}
int query(int x) {
	int s=0;
	while (x) {
		s+=ans[x];
		x-=lowbit(x);
	}
	return s;
}
inline void solve() {
	cin>>n>>L>>R;
	for (int i=1;i<=n;i++)cin>>a[i];
	et[++t1]={0,0,0};
	for (int i=1;i<=n;i++) {
		a[i]+=a[i-1];
		et[++t1]={a[i],0,i};
		et[++t1]={a[i]-R-1,-1,i};
		et[++t1]={a[i]-L,1,i};
	}
	sort(et+1,et+t1+1,cmp);
	int st=-1e18;
	et[0].s=0;
	for (int i=1;i<=t1;i++) {
		if (et[i].s==st) {
			st=et[i].s;
			et[i].s=et[i-1].s;
		}
		else {
			st=et[i].s;
			et[i].s=et[i-1].s+1;
		}
	}
	for (int i=1;i<=t1;i++)vt[et[i].id].push_back({et[i].s,et[i].op});
	for (int i=0;i<=n;i++) {
		for (int j=0;j<(int)vt[i].size();j++) {
			int s=vt[i][j].s,op=vt[i][j].op;
			if (op==0)continue;
			ans_+=query(s)*op;
		}
		for (int j=0;j<(int)vt[i].size();j++) {
			int s=vt[i][j].s,op=vt[i][j].op;
			if (op!=0)continue;
			modify(s,1);
		}
	}
	cout<<ans_<<endl;
}
/*
1<=j<=i
l<=a[i]-a[j-1]<=r
l-a[i]<=-a[j-1]<=r-a[i]

j<i
a[i]-r<=a[j]<=a[i]-l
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