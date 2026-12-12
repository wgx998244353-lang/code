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
constexpr int N=2e5+5,M=7;
int n,m;
unordered_map<string,int>mp_1,mp_2[M],mp_3[M][M];
void insert(string s) {
	mp_1[s]++;
	for (int i=0;i<m;i++) {
		string t;
		for (int j=0;j<m;j++)
			if (j!=i)t+=s[j];
		mp_2[i][t]++;
	}
	// cout<<s<<endl;
	for (int i=0;i<m;i++)
		for (int j=i+1;j<m;j++) {
			string t;
			for (int k=0;k<m;k++)
				if (k!=i&&k!=j)t+=s[k];
			mp_3[i][j][t]++;
			// cout<<i<<" "<<j<<" "<<t<<endl;
		}
}
int query(string s) {
	int ans_1=mp_1[s],ans_2=0,ans_3=0;
	for (int i=0;i<m;i++) {
		string t;
		for (int j=0;j<m;j++)
			if (j!=i)t+=s[j];
		ans_2+=mp_2[i][t]-mp_1[s];
	}
	for (int i=0;i<m;i++) {
		string q;
		for (int j=0;j<m;j++)
			if (j!=i)q+=s[j];
		for (int j=i+1;j<m;j++) {
			string t,p;
			for (int k=0;k<m;k++)
				if (k!=i&&k!=j)t+=s[k];
			for (int k=0;k<m;k++)
				if (k!=j)p+=s[k];
			ans_3+=mp_3[i][j][t];
			// cout<<i<<" "<<j<<" "<<(mp_2[i][q]-mp_1[s])+(mp_2[i][p]-mp_1[s])+mp_1[s]<<endl;
			ans_3-=(mp_2[i][q]-mp_1[s])+(mp_2[j][p]-mp_1[s])+mp_1[s];
		}
	}
	// cout<<s<<endl;
	// cout<<ans_3<<" "<<ans_2<<" "<<ans_1<<endl;
	return ans_3+ans_2+ans_1;
}
inline void solve() {
	cin>>n>>m;
	int ans=0;
	for (int i=1;i<=n;i++) {
		string s;
		cin>>s;
		ans+=query(s);
		// cout<<query(s)<<endl;
		insert(s);
	}
	cout<<ans<<endl;
}
/*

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