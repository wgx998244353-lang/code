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
int n,m,d[N],dis_1,dis_2,id_1,id_2;
vector<int>Edge[N];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		Edge[u].push_back(v);
		d[u]++;
	}
	for (int i=1;i<=n;i++) {
		if (dis_1<d[i]) {
			dis_2=dis_1;
			id_2=id_1;
			dis_1=d[i];
			id_1=i;
		}
		else if (dis_2<d[i]) {
			dis_2=d[i];
			id_2=i;
		}
	}
	for (int i=1;i<=n;i++) {
		int mx=dis_1,id=id_1;
		if (i==id_1) {
			mx=dis_2;
			id=id_2;
		}
		for (int j=0;j<(int)Edge[i].size();j++) {
			d[Edge[i][j]]++;
			if (d[Edge[i][j]]>mx) {
				mx=d[Edge[i][j]];
				id=Edge[i][j];
			}
			else if (d[Edge[i][j]]==mx)
				id=min(id,Edge[i][j]);
		}
		cout<<id<<endl;
		for (int j=0;j<(int)Edge[i].size();j++)
			d[Edge[i][j]]--;
	}
}
/*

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