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
constexpr int N=2e5+5;
int n,m,d[N*2],qt[N*2];
vector<int>e[N*2];
inline void solve() {
	for (int i=1;i<=n*2;i++)d[i]=0;
	for (int i=1;i<=n*2;i++)e[i].clear();
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int op,x,y;
		cin>>op>>x>>y;
		if (op==1) {
			e[x].push_back(y+n);
			e[y].push_back(x+n);
			d[x+n]++;d[y+n]++;
		}
		else {
			e[x+n].push_back(y);
			e[y+n].push_back(x);
			d[x]++;d[y]++;
		}
	}
	queue<int>q;
	for (int i=1;i<=n*2;i++)qt[i]=1e18;
	for (int i=1;i<=n*2;i++)
		if (!d[i]) {
			q.push(i);
			qt[i]=0;
		}
	int bt=0;
	while (!q.empty()) {
		int x=q.front();
		q.pop();
		bt++;
		for (int i=0;i<(int)e[x].size();i++) {
			int y=e[x][i];
			d[y]--;
			if (!d[y]) {
				qt[y]=qt[x]+1;
				q.push(y);
			}
		}
	}
	if (bt!=n*2)cout<<"NO"<<endl;
	else {
		cout<<"YES"<<endl;
		for (int i=1;i<=n;i++)cout<<qt[n+i]-qt[i]<<" ";
		cout<<endl;
	}
}
/*
0<=a_i+a_j
a_i-(-a_j)>=0
0>=-a_i+(-a_j)
0>=a_j-a_i

0>a_i+a_j
-1>=a_i+a_j
-1>=a_i-(-a_j)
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