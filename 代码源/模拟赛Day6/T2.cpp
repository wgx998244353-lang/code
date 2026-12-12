#include<bits/stdc++.h>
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
int n,a[N+35],vis[N][35],vq[N+35],vp[N+35],v_[N+35],pd,pb;
vector<int> e[N+35],f[N+35],dt,bt,vd[N+35],ot;
void dfs(int u,int id) {
	if (u<=n) {
		if (id==0&&!vq[u]) {
			// cout<<"dt:"<<u<<endl;
			dt.push_back(u);
			vq[u]=1;
			pd++;
		}
		if (id==1&&!vp[u]) {
			// cout<<"bt:"<<u<<endl;
			bt.push_back(u);
			vp[u]=1;
			pb++;
		}
	}
	v_[u]=1;
	for (int i=0;i<(int)vd[u].size();i++) {
		int v=vd[u][i];
		if (v_[v])continue;
		dfs(v,id);
	}
}
void DFS(int u,int id) {
	ot.push_back(u);
	if (u<=n) {
		if (id==0&&!vq[u]) {
			vq[u]=1;
			pd++;
		}
		if (id==1&&!vp[u]) {
			vp[u]=1;
			pb++;
		}
	}
	v_[u]=1;
	for (int i=0;i<(int)vd[u].size();i++) {
		int v=vd[u][i];
		if (v_[v])continue;
		DFS(v,id);
	}
}
inline void solve() {
	dt.clear();bt.clear();ot.clear();
	for (int i=1;i<=n;i++)vq[i]=vp[i]=0;
	for (int i=1;i<=n+35;i++) {
		vd[i].clear();
		v_[i]=0;
	}
	for (int i=30;i>=0;i--) {
		e[i].clear();
		f[i].clear();
	}
	n=read();
	for (int i=1;i<=n;i++) {
		a[i]=read();
		for (int j=30;j>=0;j--){
			int id=0;
			if (a[i]&(1ll<<j))id=1;
			if (!id) {
				e[j].push_back(i);
				vis[i][j]=0;
			}
			else {
				f[j].push_back(i);
				vis[i][j]=1;
			}
		}
	}
	// for (int i=1;i<(1ll<<n)-1;i++) {
	// 	int at=0,bt=0;
	// 	for (int j=1;j<=n;j++) {
	// 		if (i&(1ll<<(j-1)))at|=a[j];
	// 		else bt|=a[j];
	// 	}
	// 	if ((at^bt)==104) {
	// 		for (int j=1;j<=n;j++)
	// 			if (i&(1ll<<(j-1)))cout<<0;
	// 			else cout<<1;
	// 		cout<<endl;
	// 		for (int j=30;j>=0;j--)
	// 			if ((at^bt)&(1ll<<j))cout<<1;
	// 			else cout<<0;
	// 		cout<<endl;
	// 		break;
	// 	}
	// }
	// for (int i=30;i>=0;i--)cout<<e[i].size()<<" "<<f[i].size()<<endl;
	pd=0;pb=0;
	int ans=0;
	for (int i=30;i>=0;i--) {
		if ((int)f[i].size()==0)continue;
		int sum_1=0,sum_2=0;
		for (int j=0;j<(int)dt.size();j++) {
			int id=dt[j];
			if (vis[id][i])sum_1++;
		}
		for (int j=0;j<(int)bt.size();j++) {
			int id=bt[j];
			if (vis[id][i])sum_2++;
		}
		// if (i==2)cout<<sum_1<<" "<<sum_2<<endl;
		if (sum_1==(int)f[i].size()||sum_2==(int)f[i].size()) {
			// cout<<"cj:"<<i<<endl;
			ans+=(1ll<<i);
			continue;
		}
		int qt=0,pt=0,fp_1=0,fp_2=0,fq_1=0,fq_2=0;
		for (int j=0;j<(int)dt.size();j++) {
			int id=dt[j];
			if (vis[id][i]==1)fp_1=1;
			else fq_1=1;
		}
		for (int j=0;j<(int)bt.size();j++) {
			int id=bt[j];
			if (vis[id][i]==1)fp_2=1;
			else fq_2=1;
		}
		if (fp_1&&fp_2)continue;
		if (fp_1&&!fp_2)pt=1;
		if (!fp_1&&fp_2)qt=1;
		if (!fp_1&&!fp_2)pt=qt=1;
		if (pt) {
			ot.clear();
			int pd_=pd;
			for (int j=0;j<(int)f[i].size();j++) {
				int id=f[i][j];
				if (vq[id])continue;
				DFS(id,0);
			}
			if (pd==n) {pt=0;}
			pd=pd_;
			for (int j=0;j<(int)ot.size();j++) {
				int id=ot[j];
				v_[id]=0;
				if (id<=n)vq[id]=0;
			}
		}
		if (qt) {
			ot.clear();
			int pb_=pb;
			for (int j=0;j<(int)f[i].size();j++) {
				int id=f[i][j];
				if (vp[id])continue;
				DFS(id,1);
			}
			if (pb==n) {qt=0;}
			pb=pb_;
			for (int j=0;j<(int)ot.size();j++) {
				int id=ot[j];
				v_[id]=0;
				if (id<=n)vp[id]=0;
			}
		}
		if (pt==1&&pt==qt&&(pd!=0||pb!=0)) {
			// cout<<"bq:"<<i<<endl;
			ans+=(1ll<<i);
			for (int j=0;j<(int)f[i].size();j++) {
				int id=f[i][j];
				vd[i+n].push_back(id);
				vd[id].push_back(i+n);
			}
		}
		else if (pt) {
			// cout<<"kx:"<<i<<endl;
			ans+=(1ll<<i);
			for (int j=0;j<(int)f[i].size();j++) {
				int id=f[i][j];
				if (vq[id])continue;
				if (!v_[id])dfs(id,0);
			}
		}
		else if (qt) {
			// cout<<"kx:"<<i<<endl;
			ans+=(1ll<<i);
			for (int j=0;j<(int)f[i].size();j++) {
				int id=f[i][j];
				if (vp[id])continue;
				if (!v_[id])dfs(id,1);
			}
		}
	}
	write(ans);
	putchar('\n');
}
/*
109
218
219
*/
signed main() {
	// freopen("magic.in","r",stdin);
	// freopen("magic.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}