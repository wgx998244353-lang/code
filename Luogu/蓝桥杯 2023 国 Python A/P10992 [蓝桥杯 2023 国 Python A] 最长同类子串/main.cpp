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
		mul(a,a);
		b>>=1;
	}
	return s;
}
constexpr int N=1e5+5,base=131;
string s,t;
int n,m;
unsigned int h[2][26][N],Base[N];
unsigned int query(int op,int l,int r,int id){return h[op][id][r]-h[op][id][l-1]*Base[r-l+1];}
unordered_map<unsigned int,bool>mp;
bool ck(int k) {
	mp.clear();
	for (int i=1;i<=n-k+1;i++) {
		unsigned int id=0;
		for (int j=0;j<26;j++)
			id^=query(0,i,i+k-1,j);
		mp[id]=true;
	}
	for (int i=1;i<=m-k+1;i++) {
		unsigned int id=0;
		for (int j=0;j<26;j++)
			id^=query(1,i,i+k-1,j);
		if (mp[id])return true;
	}
	return false;
}
inline void solve() {
	cin>>s>>t;
	n=s.size();
	m=t.size();
	Base[0]=1;
	for (int i=1;i<=min(n,m);i++)Base[i]=Base[i-1]*base;
	s=" "+s;
	t=" "+t;
	for (int i=1;i<=n;i++) {
		h[0][s[i]-'a'][i]=1353452;
		for (int j=0;j<26;j++)
			h[0][j][i]=h[0][j][i-1]*base+h[0][j][i];
	}
	for (int i=1;i<=m;i++) {
		h[1][t[i]-'a'][i]=1353452;
		for (int j=0;j<26;j++)
			h[1][j][i]=h[1][j][i-1]*base+h[1][j][i];
	}
	int l=1,r=min(n,m);
	while (l<=r) {
		int mid=(l+r)/2;
		if (ck(mid))l=mid+1;
		else r=mid-1;
	}
	write(r);
	putchar('\n');
}
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}