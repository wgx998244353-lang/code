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
int n,a[N*2],c[N],b[N];
queue<int>q;
inline void solve() {
	while (!q.empty())q.pop();
	for (int i=1;i<=n;i++)b[i]=c[i]=0;
	cin>>n;
	for (int i=1;i<=n*2;i++) {
		cin>>a[i];
		c[a[i]]++;
	}
	int qt=0;
	for (int i=1;i<=n;i++)
		if (c[i])qt++;
	int id=1;
	for (int i=1;i<=n;i++) {
		if (!c[i])continue;
		if (c[i]==1) {
			q.push(i);
			continue;
		}
		b[id]=i;
		id++;
		c[i]-=2;
		while(c[i]&&!q.empty()) {
			b[id]=q.front();
			q.pop();
			id++;
			c[i]--;
		}
		while (c[i]>=2) {
			b[id]=i;
			id++;
			c[i]-=2;
		}
		if (c[i])q.push(i);
	}
	//114155
	if (!q.empty()||id!=n+1) {
		cout<<"No"<<endl;
		return;
	}
	//1 1 4 5 5
	cout<<"Yes"<<endl;
	for (int i=1;i<=n;i++)cout<<b[i]<<" ";
	cout<<endl;
}
/*
2 2 2 3 3 3

2 3 2
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}