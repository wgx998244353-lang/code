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
constexpr int N=300+5;
int n,m,x,y,id,vis[N],dis[N],col[N],nxt[N];
struct edeg{int u,v;}Edge[N];
vector<pii>e[N];
bool bfs() {
	for (int i=1;i<=n;i++)vis[i]=0;
	queue<int>q;
	q.push(x);
	vis[x]=1;
	dis[x]=0;
	while(!q.empty()) {
		int u=q.front();
		q.pop();
		for(int i=0;i<(int)e[u].size();i++) {
			int v=e[u][i].first,id_=e[u][i].second;
			if (id_==id)continue;
			if (vis[v])continue;
			vis[v]=1;dis[v]=dis[u]+1;
			q.push(v);
		}
	}
	if (vis[y])return true;
	return false;
}
bool bfsA() {
	queue<int>q;

}
inline void solve() {
	cin>>n>>m>>x>>y;
	id=0;
	for (int i=1;i<=m;i++) {
		int u,v;
		cin>>u>>v;
		e[u].push_back({v,i});
		e[v].push_back({u,i});
		Edge[i]={u,v};
		if (u==x&&v==y||u==y||v==x)id=i;
	}
	if (!id) {
		cout<<"Yes"<<endl;
		for (int i=1;i<=m;i++) {
			if (Edge[i].u==x||Edge[i].u==y)swap(Edge[i].u,Edge[i].v);
			cout<<Edge[i].u<<" "<<Edge[i].v<<endl;
		}
		return;
	}
	if (bfs()) {
		cout<<"Yes"<<endl;
		vector<int>qt;
		qt.push_back(y);
		int dt=y;
		while (true) {
			for (int j=0;j<(int)e[dt].size();j++) {
				int bt=e[dt][j].first;
				if (dis[bt]+1==dis[dt]) {
					dt=bt;
					break;
				}
			}
			qt.push_back(dt);
			if (dt==x)break;
		}
		int len=(int)qt.size();
		for (int i=0;i<(int)qt.size();i++) {
			nxt[qt[i]]=qt[(i+1)%len];
			col[qt[i]]=1;
		}
		for (int i=1;i<=m;i++) {
			int u=Edge[i].u,v=Edge[i].v;
			if (col[u]==col[v]) {
				if (col[u]) {
					if (nxt[u]==v)cout<<u<<" "<<v<<endl;
					else {
						swap(u,v);
						cout<<u<<" "<<v<<endl;
					}
				}
				else cout<<u<<" "<<v<<endl;
			}
			else {
				if (col[u])swap(u,v);
				cout<<u<<" "<<v<<endl;
			}
		}
		return;
	}
	if (bfsA()) {
		cout<<"Yes"<<endl;

		return;
	}
	if (bfsB()) {
		cout<<"Yes"<<endl;

		return;
	}
	cout<<"No"<<endl;
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}