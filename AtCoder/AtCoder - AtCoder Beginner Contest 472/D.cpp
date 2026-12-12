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
constexpr int N=5e5+5;
int n,m,k,vx[N],vy[N],f[4][2]={{1,0},{0,1},{-1,0},{0,-1}};
vector<int>a[N],vis[N];
struct edge{int s,x,y;};
inline void solve() {
	cin>>n>>m>>k;
	for (int i=1;i<=n;i++) {
		a[i].resize(m+5);
		vis[i].resize(m+5);
		for (int j=1;j<=m;j++) {
			char c;
			cin>>c;
			if (c=='#') {
				a[i][j]=1;
				vx[i]=vy[j]=1;
			}
			else a[i][j]=0;
		}
	}
	queue<edge>pq;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++) {
			if (vx[i]||vy[j])continue;
			pq.push({k,i,j});
			vis[i][j]=1;
		}
	while (!pq.empty()) {
		edge qp=pq.front();
		pq.pop();
		int s=qp.s,x=qp.x,y=qp.y;
		if (s<=0)continue;
		for (int i=0;i<4;i++) {
			int xx=x+f[i][0],yy=y+f[i][1];
			if (xx<1||yy<1||xx>n||yy>m||a[xx][yy]||vis[xx][yy]) continue;
			vis[xx][yy]=1;
			pq.push({s-1,xx,yy});
		}
	}
	int ans=0;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=m;j++)
			if (vis[i][j])ans++;
	cout<<ans<<endl;
}
/*
a[i]<l
r<a[i+1]
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}