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
constexpr int N=6e5+5,M=24;
int n,m,d[N];
struct node{int son[2],ans;};
struct P_trie{
	node tree[N*M];
	int cnt,root[N];
	void modify(int now_p,int last_p,int pos) {
		for (int i=M;i>=0;i--) {
			int op=0;
			if (pos&(1ll<<i))op=1;
			if (!tree[now_p].son[op])tree[now_p].son[op]=++cnt;
			tree[now_p].son[op^1]=tree[last_p].son[op^1];
			now_p=tree[now_p].son[op];
			last_p=tree[last_p].son[op];
			tree[now_p].ans=tree[last_p].ans+1;
		}
	}
	int query(int p_l,int p_r,int pos) {
		int ans=0;
		for (int i=M;i>=0;i--) {
			int op=0;
			if (pos&(1ll<<i))op=1;
			if (tree[tree[p_r].son[op^1]].ans-tree[tree[p_l].son[op^1]].ans!=0) {
				ans^=(1ll<<i);
				p_r=tree[p_r].son[op^1];
				p_l=tree[p_l].son[op^1];
			}
			else {
				p_r=tree[p_r].son[op];
				p_l=tree[p_l].son[op];
			}
		}
		return ans;
	}
}P_trie;
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {
		cin>>d[i];
		d[i]^=d[i-1];
		P_trie.root[i]=++P_trie.cnt;
		P_trie.modify(P_trie.root[i],P_trie.root[i-1],d[i]);
	}
	for (int i=1;i<=m;i++) {
		char op;
		int l,r,x;
		cin>>op;
		if (op=='A') {
			cin>>x;
			d[++n]=x;
			d[n]^=d[n-1];
			P_trie.root[n]=++P_trie.cnt;
			P_trie.modify(P_trie.root[n],P_trie.root[n-1],d[n]);
		}
		else {
			cin>>l>>r>>x;
			l--;r--;
			int at=d[n]^x;
			if (l==0)cout<<max(P_trie.query(P_trie.root[0],P_trie.root[r],at),at)<<endl;
			else cout<<P_trie.query(P_trie.root[l-1],P_trie.root[r],at)<<endl;
		}
	}
}
/*
a[i]<l
r<a[i+1]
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