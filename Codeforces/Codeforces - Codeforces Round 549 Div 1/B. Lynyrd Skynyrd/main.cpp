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
constexpr int N=2e5+5;
int n,m,q,a[N],d[N],c[N],fa[N][21],dep[N],rd[N],L[N];
vector<int>e[N];
void dfs(int u,int fa_) {
	dep[u]=dep[fa_]+1;
	fa[u][0]=fa_;
	for (int i=1;i<=20;i++)
		fa[u][i]=fa[fa[u][i-1]][i-1];
	for (int i=0;i<(int)e[u].size();i++) {
		int v=e[u][i];
		if (v==fa_)continue;
		dfs(v,u);
	}
}
int st[N][21];
int get_ans(int l,int r) {
	int lg_2=(int)log2(r-l+1);
	return max(st[l][lg_2],st[r-(1ll<<lg_2)+1][lg_2]);
}
inline void solve() {
	cin>>n>>m>>q;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		c[a[i]]=i;
	}
	for (int i=1;i<=n;i++)d[i]=0;
	for (int i=1;i<=m;i++) {
		int x;
		cin>>x;
		x=c[x];
		if (d[(x-2+n)%n+1]!=0) {
			e[d[(x-2+n)%n+1]].push_back(i);
			rd[i]++;
		}
		d[x]=i;
	}
	dep[0]=-1;
	for (int i=1;i<=m;i++)
		if (!rd[i])dfs(i,0);
	for (int i=1;i<=m;i++) {
		if (dep[i]<n-1)continue;
		int sum=n-1,id=i;
		for (int j=20;j>=0;j--)
			if (sum>=(1ll<<j)) {
				sum-=1ll<<j;
				id=fa[id][j];
			}
		L[i]=id;
	}
	for (int i=1;i<=m;i++)st[i][0]=L[i];
	for (int j=1;j<=20;j++)
		for (int i=1;i+(1ll<<j)-1<=m;i++)
			st[i][j]=max(st[i][j-1],st[i+(1ll<<(j-1))][j-1]);
	for (int i=1;i<=q;i++) {
		int l,r;
		cin>>l>>r;
		int lt=get_ans(l,r);
		if (lt>=l)cout<<1;
		else cout<<0;
	}
	cout<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}