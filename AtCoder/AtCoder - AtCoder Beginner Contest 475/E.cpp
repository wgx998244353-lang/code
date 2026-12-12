#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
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
constexpr int N=3e4+5,K=200+5,Q=5e4+5;
int n,m,k,q,d[N][K],tree[(N+Q)*K][2],sum[(N+Q)*K],tot;
string t,s[N];
void add(int x,int s) {
	int p=0;
	for (int i=1;i<=k;i++) {
		int id=d[x][i];
		if (!tree[p][id])tree[p][id]=++tot;
		p=tree[p][id];
		sum[p]+=s;
	}
}
int query(int x) {
	int p=0,s=0;
	for (int i=1;i<=k;i++) {
		int id=d[x][i];
		if (s+sum[tree[p][1]]<=m) {
			s+=sum[tree[p][1]];
			if (id)return true;
			p=tree[p][0];
		}
		else {
			if (!id)return false;
			p=tree[p][1];
		}
		if (s==m)break;
	}
	return false;
}
inline void solve() {
	cin>>n>>m>>k>>t;
	t=" "+t;
	for (int i=1;i<=n;i++) {
		cin>>s[i];
		s[i]=" "+s[i];
		for (int j=1;j<=k;j++)
			if (t[j]==s[i][j])d[i][j]=1;
			else d[i][j]=0;
		add(i,1);
	}
	cin>>q;
	for (int i=1;i<=q;i++) {
		int id,x;
		cin>>id>>x;
		add(id,-1);
		d[id][x]^=1;
		add(id,1);
		int flag=query(id);
		if (flag)cout<<"Yes"<<endl;
		else cout<<"No"<<endl;
	}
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