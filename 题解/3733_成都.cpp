#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=998244353;
inline int read() {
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
void write(int x) {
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
inline int MOD(int a){return (a%mod+mod)%mod;}
inline int add(int a,int b){return (MOD(a)+MOD(b))%mod;}
inline int red(int a,int b){return (MOD(a)-MOD(b)+mod)%mod;}
inline int mul(int a,int b){return MOD(a)*MOD(b)%mod;}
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
constexpr int N=5000+5;
int n,m,dis_1[N],dis_2[N],up[N],t1,mxd,dep[N],sum[N],w[N],val[N],val_[N],sz[N],mx[N];
struct edge{int u,v;}ed[N];
vector<int>Edge[N];
struct Matrix{
	int n,m,a[105][105];
}f,dt;
inline Matrix mul_matrix(Matrix at,Matrix bt) {
	Matrix ct={};
	ct.n=at.n;ct.m=bt.m;
	for (int i=1;i<=at.n;i++)
		for (int j=1;j<=at.m;j++)
			for (int k=1;k<=bt.m;k++)
				ct.a[i][k]=add(ct.a[i][k],mul(at.a[i][j],bt.a[j][k]));
	return ct;
}
inline Matrix qpow_matrix(Matrix at,int bt) {
	Matrix s=at;
	bt--;
	while (bt) {
		if (bt&1)s=mul_matrix(s,at);
		at=mul_matrix(at,at);
		bt>>=1;
	}
	return s;
}
void dfs_Fi(int u,int fa){
	dis_1[u]=dis_2[u]=0;
	for(int i=0;i<(int)Edge[u].size();i++){
		int v=Edge[u][i];
		if(v==fa)continue;
		dfs_Fi(v,u);
		if(dis_1[u]<dis_1[v]+1){
			dis_2[u]=dis_1[u];
			dis_1[u]=dis_1[v]+1;
		}
		else if(dis_2[u]<dis_1[v]+1)
			dis_2[u]=dis_1[v]+1;
	}
}
void dfs_Se(int u,int fa){
	for(int i=0;i<(int)Edge[u].size();i++){
		int v=Edge[u][i];
		if(v==fa)continue;
		if(dis_1[u]==dis_1[v]+1)up[v]=max(up[u],dis_2[u])+1;
		else up[v]=max(up[u],dis_1[u])+1;
		dfs_Se(v,u);
	}
}
void DFS_Fi(int u,int fa){
	dep[u]=dep[fa]+1;
	mxd=max(mxd,dep[u]);
	for(int i=0;i<(int)Edge[u].size();i++){
		int v=Edge[u][i];
		if(v==fa)continue;
		DFS_Fi(v,u);
	}
}
void DFS_Se(int u,int fa,int id){
	sz[id]++;
	if(dep[u]==mxd)sum[id]++;
	for(int i=0;i<(int)Edge[u].size();i++){
		int v=Edge[u][i];
		if(v==fa)continue;
		DFS_Se(v,u,id);
	}
}
inline void solve() {
	cin>>n>>m;
	int n0=n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		Edge[u].push_back(v);
		Edge[v].push_back(u);
		ed[i]={u,v};
	}
	if(n==1){
		cout<<1<<endl;
		return;
	}
	if(m==1){
		cout<<n<<endl;
		return;
	}
	dfs_Fi(1,0);
	dfs_Se(1,0);
	for(int i=1;i<=n;i++){
		if(up[i]>dis_1[i]){
			dis_2[i]=dis_1[i];
			dis_1[i]=up[i];
		}
		else if(up[i]>dis_2[i])
			dis_2[i]=up[i];
	}
	int id=0;
	int id_1=0,id_2=0,mx__=-1e18;
	for(int i=1;i<=n;i++)mx__=max(mx__,dis_1[i]+dis_2[i]);
	for(int i=1;i<=n;i++){
		if(dis_1[i]+dis_2[i]!=mx__)continue;
		if(dis_1[i]==dis_2[i])id=i;
		else if(dis_1[i]==dis_2[i]+1){
			if(!id_1)id_1=i;
			else id_2=i;
		}
	}
	if(!id){
		for(int i=1;i<=n;i++)Edge[i].clear();
		n++;
		id=n;
		for(int i=1;i<n-1;i++){
			int u=ed[i].u,v=ed[i].v;
			if((u==id_1&&v==id_2)||(u==id_2&&v==id_1))continue;
			Edge[u].push_back(v);
			Edge[v].push_back(u);
		}
		Edge[id].push_back(id_1);
		Edge[id_1].push_back(id);
		Edge[id].push_back(id_2);
		Edge[id_2].push_back(id);
	}
	dep[id]=0;
	int mx_=-1e18;
	for(int i=0;i<(int)Edge[id].size();i++){
		int root=Edge[id][i];
		++t1;
		mxd=-1e18;
		DFS_Fi(root,id);
		DFS_Se(root,id,t1);
		mx[t1]=mxd;
		mx_=max(mx_,mxd);
	}
	for(int i=1;i<=t1;i++){
		int c=(mx[i]==mx_?sum[i]:0);
		if(c){
			w[c]++;
			val_[c]+=sz[i];
		}
	}
	vector<int>vt;
	for(int i=1;i<=n;i++)
		if(w[i])vt.push_back(i);
	for(int i=0;i<(int)vt.size();i++) {
		int ways=red(mul(w[vt[i]],n0),val_[vt[i]]);
		val[i+1]=mul(vt[i],ways);
	}
	f.n=f.m=vt.size();
	for(int i=0;i<(int)vt.size();i++)
		for(int j=0;j<(int)vt.size();j++)
			if(i!=j)f.a[i+1][j+1]=mul(vt[j],w[vt[j]]);
			else f.a[i+1][j+1]=mul(vt[i],red(w[vt[i]],1));
	if(m==2){
		int ans=0;
		for(int i=1;i<=(int)vt.size();i++)ans=add(ans,val[i]);
		cout<<ans<<endl;
		return;
	}
	f=qpow_matrix(f,m-2);
	int ans=0,k=vt.size();
	for(int j=1;j<=k;j++){
		int sum=0;
		for(int i=1;i<=k;i++)
			sum=add(sum,mul(val[i],f.a[i][j]));
		ans=add(ans,sum);
	}
	cout<<ans<<endl;
}
/*

*/
signed main() {
	freopen("chengdu.in","r",stdin);
	freopen("chengdu.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
//	cin>>T;
	while (T--){solve();}
	return 0;
}
