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
constexpr int N=500+5;
int n,fa[N];
int find(int x) {
	if (x==fa[x])return x;
	return fa[x]=find(fa[x]);
}
bitset<N>f[N];
struct node{int u,v;};
vector<node>Edge;
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)f[i].reset();
	for (int i=1;i<=n;i++)fa[i]=i;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++) {
			char c;
			cin>>c;
			f[i][j]=c-'0';
			if (f[i][j]) {
				int fu=find(i),fv=find(j);
				if (fu==fv)continue;
				fa[fu]=fv;
			}
		}
	bool flag=true;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++) {
			if (f[i][j])continue;
			bitset<N>r=f[i]&f[j];
			if (r.none()) {
				flag=false;
				break;
			}
		}
	if (!flag)cout<<"NO"<<endl;
	else {
		Edge.clear();
		cout<<"YES"<<endl;
		for (int i=1;i<=n;i++)
			for (int j=i+1;j<=n;j++)
				if (f[i][j])Edge.push_back({i,j});
		cout<<(int)Edge.size()<<endl;
		for (int i=0;i<(int)Edge.size();i++)cout<<Edge[i].u<<" "<<Edge[i].v<<endl;
	}
}
/*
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