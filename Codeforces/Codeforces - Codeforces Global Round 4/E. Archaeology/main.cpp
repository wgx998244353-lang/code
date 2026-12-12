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
constexpr int N=2e6+5;
string s;
int n,t1,t2,d[N],b[N];
int c[26];
inline void solve() {
	cin>>s;
	n=(int)s.size();
	s=" "+s;
	int l=1,r=n;
	while (l<=r) {
		if (r-l+1<4) {
			d[++t1]=s[l]-'a';
			break;
		}
		c[s[l]-'a']++;
		c[s[l+1]-'a']++;
		c[s[r]-'a']++;
		c[s[r-1]-'a']++;
		if (c[s[l]-'a']==2) {
			d[++t1]=s[l]-'a';
			b[++t2]=s[l]-'a';
		}
		else if (c[s[l+1]-'a']==2) {
			d[++t1]=s[l+1]-'a';
			b[++t2]=s[l+1]-'a';
		}
		c[s[l]-'a']--;
		c[s[l+1]-'a']--;
		c[s[r]-'a']--;
		c[s[r-1]-'a']--;
		l+=2;
		r-=2;
	}
	for (int i=1;i<=t1;i++)cout<<char(d[i]+'a');
	for (int i=t2;i>=1;i--)cout<<char(b[i]+'a');
	cout<<endl;
}
/*
*/
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}