#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int p=131,mod=998244353;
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
constexpr int N=3e5+10;
int n,B,len[N],hash_[2][N],P[N],q,tree[26][N*2],tot,deep[N*2],val[2][N*2],ans,ans_[N],vis[N],g[N],F[N],G[N];
string s[N],t[N];
vector<int>as[N],at[N],que[N],pt,qt[N];
void init(vector<int> &a,string s_,int l) {
	a.resize(l+5);
	hash_[0][0]=0;
	for (int i=1;i<=l;i++)hash_[0][i]=add(mul(hash_[0][i-1],p),s_[i]-'a');
	hash_[1][l+1]=0;
	for (int i=l;i>=1;i--)hash_[1][i]=add(mul(hash_[1][i+1],p),s_[i]-'a');
	for (int i=1;i<=l;i++)
		if (hash_[0][i]==red(hash_[1][1],mul(hash_[1][i+1],P[i])))
			a[i]=1;
}
void insert(vector<int> a,string s,int l,int op) {
	int p=0;
	for (int i=1;i<=l;i++) {
		int id_=s[i]-'a';
		if (!tree[id_][p]) {
			tree[id_][p]=++tot;
			deep[tot]=deep[p]+1;
		}
		p=tree[id_][p];
		val[op][p]+=a[i];
	}
}
void clear() {
	for (int i=0;i<=tot;i++) {
		for (int j=0;j<26;j++)
			tree[j][i]=0;
		deep[i]=0;
		val[0][i]=val[1][i]=0;
	}
	tot=0;
}
inline void solve() {
	P[0]=1;
	for (int i=1;i<=N-5;i++)P[i]=mul(P[i-1],p);
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>s[i];
		len[i]=(int)s[i].size();
		t[i]=s[i];
		reverse(t[i].begin(),t[i].end());
		s[i]=" "+s[i];
		t[i]=" "+t[i];
		init(as[i],s[i],len[i]);
		init(at[i],t[i],len[i]);
		insert(as[i],s[i],len[i],0);
		insert(at[i],t[i],len[i],1);
		B+=len[i];
	}
	ans=0;
	for (int i=1;i<=tot;i++)ans+=val[0][i]*val[1][i]*deep[i];
	for (int i=1;i<=n;i++) {
		for (int j=1,p=0;j<=len[i];j++) {
			p=tree[s[i][j]-'a'][p];
			g[i]+=as[i][j]*val[1][p]*j;
		}
		for (int j=1,p=0;j<=len[i];j++) {
			p=tree[t[i][j]-'a'][p];
			g[i]+=at[i][j]*val[0][p]*j;
		}
	}
	cin>>q;
	B=(int)sqrt(B);
	for (int i=1;i<=q;i++) {
		int k;
		cin>>k;
		pt.clear();
		que[i].resize(k+5);
		for (int j=1;j<=k;j++) {
			cin>>que[i][j];
			vis[que[i][j]]=i;
		}
		if (k>=B) {
			for (int j=1;j<=n;j++)
				if (vis[j]!=i)pt.push_back(j);
		}
		else {
			ans_[i]=ans;
			for (int j=1;j<=k;j++) {
				int id=que[i][j];
				ans_[i]-=g[id];
				if (len[id]<B)pt.push_back(id);
				else qt[id].push_back(i);
			}
		}
		if ((int)pt.size()!=0) {
			clear();
			for (int j=0;j<(int)pt.size();j++) {
				int id=pt[j];
				insert(as[id],s[id],len[id],0);
				insert(at[id],t[id],len[id],1);
			}
			for (int j=1;j<=tot;j++)ans_[i]+=val[0][j]*val[1][j]*deep[j];
		}
	}
	for (int i=1;i<=n;i++) {
		if (!(int)qt[i].size())continue;
		clear();
		insert(as[i],s[i],len[i],0);
		insert(at[i],t[i],len[i],1);
		for (int k=1;k<=n;k++) {
			//(k,i)
			G[k]=0;
			for (int j=1,p=0;j<=len[k];j++) {
				p=tree[s[k][j]-'a'][p];
				if (!p)break;
				G[k]+=as[k][j]*val[1][p]*j;
			}
			//(i,k)
			F[k]=0;
			for (int j=1,p=0;j<=len[k];j++) {
				p=tree[t[k][j]-'a'][p];
				if (!p)break;
				F[k]+=at[k][j]*val[0][p]*j;
			}
		}
		for (int j=0;j<(int)qt[i].size();j++) {
			int id=qt[i][j];
			for (int k=0;k<(int)que[id].size();k++) {
				int id_=que[id][k];
				ans_[id]+=F[id_];
				if (len[id_]<B)ans_[id]+=G[id_];
			}
		}
	}
	for (int i=1;i<=q;i++)cout<<ans_[i]<<endl;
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