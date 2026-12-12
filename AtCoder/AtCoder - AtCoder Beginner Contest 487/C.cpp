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
constexpr int N=500+5;
int n,a[N][N],f[4][2]={{1,0},{-1,0},{0,1},{0,-1}};
int vis[N][N],dp[N][N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++)
			cin>>a[i][j];
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++)
			dp[i][j]=1e18;
	priority_queue<pair<int,pii>,vector<pair<int,pii>>,greater<>> pq;
	pq.push({1,{1,1}});
	dp[1][1]=1;
	while (!pq.empty()) {
		pair<int,pii> p=pq.top();
		pq.pop();
		int x=p.second.first,y=p.second.second,s=p.first;
		if (vis[x][y])continue;
		vis[x][y]=1;
		int op=(x+y)%2;
		for (int i=0;i<4;i++) {
			int xx=x+f[i][0],yy=y+f[i][1];
			if (xx<1||yy<1||xx>n||yy>n)continue;
			bool flag=false;
			if (op==0&&a[xx][yy]<a[x][y])flag=true;
			if (op==1&&a[xx][yy]>a[x][y])flag=true;
			if (flag&&dp[xx][yy]>s+1) {
				// if (xx==3&&yy==3)cout<<x<<" "<<y<<" "<<op<<" "<<a[x][y]<<" "<<a[xx][yy]<<" "<<s<<endl;
				dp[xx][yy]=s+1;
				pq.push({s+1,{xx,yy}});
			}
		}
	}
	// cout<<dp[2][3]<<endl;
	if (dp[n][n]==(int)1e18)cout<<-1<<endl;
	else cout<<dp[n][n]<<endl;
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