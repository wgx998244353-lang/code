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
int n,s,a[N],vis[N];
inline void solve_1() {
	cin>>n>>s;
	s--;
	for (int i=1;i<=n;i++)a[i]=!!(s&(1ll<<(i-1)));
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		if (u>v)swap(u,v);
		if ((a[u]^a[v])==0)cout<<u<<" "<<v<<endl;
		else cout<<v<<" "<<u<<endl;
		cout.flush();
	}
}
vector<int>e[N*2];
inline void solve_2() {
	cin>>n;
	for (int i=1;i<=n*2;i++) {
		e[i].clear();
		vis[i]=0;
	}
	for (int i=1;i<n;i++) {
		int u,v;
		cin>>u>>v;
		if (u<v) {
			e[u].push_back(v);
			e[v].push_back(u);
			e[u+n].push_back(v+n);
			e[v+n].push_back(u+n);
		}
		else {
			e[u].push_back(v+n);
			e[v+n].push_back(u);
			e[v].push_back(u+n);
			e[u+n].push_back(v);
		}
	}
	queue<int>q;
	q.push(n);
	vis[n]=1;
	while (!q.empty()) {
		int u=q.front();
		q.pop();
		for (int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i];
			if (vis[v])continue;
			q.push(v);
			vis[v]=1;
		}
	}
	int ans=0;
	for (int i=n;i>=1;i--) {
		ans*=2;
		if (vis[i+n])ans++;
	}
	cout<<ans+1<<endl;
	cout.flush();
}
/*

*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1,op;
	cin>>T>>op;
	while (T--) {
		if (op==1)solve_1();
		else solve_2();
	}
	return 0;
}