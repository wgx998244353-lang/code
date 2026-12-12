#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod_=1e9+7;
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
constexpr int N=1e6+5;
struct Hash{
	int len,hash[N],p,mod,P[N];
	int add(int a,int b){return (a+b)%mod;}
	int red(int a,int b){return (a-b+mod)%mod;}
	int mul(int a,int b){return (a%mod)*(b%mod)%mod;}
	int ans(int l,int r) {return red(hash[r],mul(P[r-l+1],hash[l-1]));}
	void init_p(int n) {
		P[0]=1;
		for (int i=1;i<=n;i++)
			P[i]=mul(P[i-1],p);
	}
	inline void add_hash(char x) {
		len++;
		hash[len]=add(mul(hash[len-1],p),x-'a');
	}
	inline void red_hash() {len--;}
}has_1,has_2;
int n;
string s;
map<int,int>mp;
inline void solve() {
	cin>>s;
	n=(int)s.size();
	s=" "+s;
	has_1.p=127;
	has_1.mod=1e9+9;
	has_1.init_p(n);
	has_2.p=131;
	has_2.mod=1e9+21;
	has_2.init_p(n);
	int ans=0;
	for (int i=1;i<=n;i++) {
		if (s[i]=='-') {
			for (int j=1;j<=has_1.len;j++) {
				mp[(has_1.ans(j,has_1.len)+has_2.ans(j,has_2.len))%mod_]--;
				if (!mp[(has_1.ans(j,has_1.len)+has_2.ans(j,has_2.len))%mod_])ans--;
			}
			has_1.red_hash();
			has_2.red_hash();
		}
		else {
			has_1.add_hash(s[i]-'a');
			has_2.add_hash(s[i]-'a');
			for (int j=1;j<=has_1.len;j++) {
				if (!mp[(has_1.ans(j,has_1.len)+has_2.ans(j,has_2.len))%mod_])ans++;
				mp[(has_1.ans(j,has_1.len)+has_2.ans(j,has_2.len))%mod_]++;
			}
		}
		cout<<ans<<endl;
	}
}
/*
*/
signed main() {
	freopen("hashit.in","r",stdin);
	freopen("hashit.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}