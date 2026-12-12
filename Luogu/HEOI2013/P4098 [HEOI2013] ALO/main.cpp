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
constexpr int N=5e4+5;
int n,a[N],L[N],R[N],st[N][25],log_2[N];
vector<pii>e[N];
stack<int>sk;
int rmq(int l,int r) {
	int log=log_2[r-l+1];
	return max(st[l][log],st[r-(1ll<<log)+1][log]);
}
struct node{int mx,son[2];};
struct trie {
	node tree[N*30];
	int tot;
	void change(int p,int s,int i,int val) {
		if (i==-1) {
			tree[p].mx=val;
			return;
		}
		int id=0;
		if (s&(1ll<<i))id=1;
		if (!tree[p].son[id])tree[p].son[id]=++tot;
		change(tree[p].son[id],s,i-1,val);
		tree[p].mx=max(tree[tree[p].son[0]].mx,tree[tree[p].son[1]].mx);
	}
	int query(int p,int s,int i,int l) {
		if (i==-1)return 0;
		int id=0;
		if (s&(1ll<<i))id=1;
		if (tree[p].son[id^1]&&tree[tree[p].son[id^1]].mx>=l)return query(tree[p].son[id^1],s,i-1,l)+(1ll<<i);
		return query(tree[p].son[id],s,i-1,l);
	}
}trie;
inline void solve() {
	cin>>n;
	st[0][0]=a[0]=1e18;
	st[n+1][0]=a[n+1]=1e18;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		st[i][0]=a[i];
	}
	for (int j=1;j<=20;j++) {
		for (int i=0;i+(1ll<<j)-1<=n+1;i++) {
			st[i][j]=max(st[i][j-1],st[i+(1ll<<(j-1))][j-1]);
		}
	}
	for (int i=2;i<=n+1;i++)log_2[i]=log_2[i/2]+1;
	sk.push(0);
	for (int i=1;i<=n;i++) {
		while (!sk.empty()&&a[sk.top()]<a[i])sk.pop();
		L[i]=sk.top();
		sk.push(i);
	}
	sk.push(n+1);
	for (int i=n;i>=1;i--) {
		while (!sk.empty()&&a[sk.top()]<a[i])sk.pop();
		R[i]=sk.top();
		sk.push(i);
	}
	for (int i=1;i<=n;i++) {
		if (L[i]!=0) {
			int l=0,r=L[i]-1;
			while (l<=r) {
				int mid=(l+r)/2;
				if (rmq(mid,L[i]-1)>a[i])l=mid+1;
				else r=mid-1;
			}
			e[R[i]-1].push_back({r+1,a[i]});
			// cout<<"L:"<<endl;
			// cout<<r+1<<" "<<i<<" "<<R[i]-1<<endl;
		}
		if (R[i]!=n+1) {
			int l=R[i]+1,r=n+1;
			while (l<r) {
				int mid=(l+r)/2;
				if (rmq(R[i]+1,mid)<a[i])l=mid+1;
				else r=mid;
			}
			e[l-1].push_back({L[i]+1,a[i]});
			// cout<<"R:"<<endl;
			// cout<<L[i]+1<<" "<<i<<" "<<l-1<<endl;
		}
	}
	int mx=0;
	for (int i=1;i<=n;i++) {
		trie.change(0,a[i],30,i);
		for (int j=0;j<(int)e[i].size();j++) {
			int l=e[i][j].first,s=e[i][j].second;
			mx=max(mx,trie.query(0,s,30,l));
		}
	}
	cout<<mx<<endl;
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