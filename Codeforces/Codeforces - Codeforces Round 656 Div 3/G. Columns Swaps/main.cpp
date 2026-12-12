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
int n,fa[N*2];
struct edge{int op,id;}e[N][2];
vector<int>dt[N*2],ans;
int find(int x) {
	if (fa[x]==x)return x;
	return fa[x]=find(fa[x]);
}
bool merge(int u,int v) {
	int fu=find(u),fv=find(v);
	if (fu==fv)return false;
	fa[fv]=fu;
	return true;
}
inline void solve() {
	cin>>n;
	ans.clear();
	for (int i=1;i<=n;i++)e[i][0].op=e[i][1].op=0;
	for (int i=1;i<=n*2;i++)dt[i].clear();
	for (int i=1;i<=n*2;i++)fa[i]=i;
	bool flag=false;
	for (int i=1;i<=n;i++) {
		int a;
		cin>>a;
		if (!e[a][0].op) {
			e[a][0].op=1;
			e[a][0].id=i;
		}
		else if (!e[a][1].op){
			e[a][1].op=1;
			e[a][1].id=i;
		}
		else flag=true;
	}
	for (int i=1;i<=n;i++) {
		int a;
		cin>>a;
		if (!e[a][0].op) {
			e[a][0].op=2;
			e[a][0].id=i;
		}
		else if (!e[a][1].op){
			e[a][1].op=2;
			e[a][1].id=i;
		}
		else flag=true;
	}
	if (flag) {
		cout<<-1<<endl;
		return;
	}
	for (int i=1;i<=n;i++)
		if (e[i][0].op==e[i][1].op) {
			merge(e[i][0].id,e[i][1].id+n);
			merge(e[i][0].id+n,e[i][1].id);
			// cout<<"bt:"<<e[i][0].id<<" "<<e[i][1].id<<endl;
		}
		else {
			merge(e[i][0].id,e[i][1].id);
			merge(e[i][0].id+n,e[i][1].id+n);
			// cout<<"xt:"<<e[i][0].id<<" "<<e[i][1].id<<endl;
		}
	for (int i=1;i<=n;i++)dt[find(i)].push_back(i);
	for (int i=1;i<=n;i++)
		if (dt[i].size()<dt[i+n].size()) {
			for (int j=0;j<(int)dt[i].size();j++)
				ans.push_back(dt[i][j]);
		}
		else {
			for (int j=0;j<(int)dt[i+n].size();j++)
				ans.push_back(dt[i+n][j]);
		}
	cout<<ans.size()<<endl;
	for (int i=0;i<(int)ans.size();i++)cout<<ans[i]<<" ";
	cout<<endl;
}
/*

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