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
constexpr int N=1e6+5;
int n,ans_1,ans_2;
string s;
inline void solve() {
	cin>>s;
	n=s.size();
	s=" "+s;
	ans_1=ans_2=0;
	for (int i=1;i<=n;i++) {
		if (s[i]=='.')continue;
		if (i+2<=n&&s[i]=='b'&&s[i+1]=='o'&&s[i+2]=='y') {
			ans_1++;
			i+=2;
		}
		else if (i+1<=n&&s[i]=='b'&&s[i+1]=='o') {
			ans_1++;
			i+=1;
		}
		else if (i<=n&&s[i]=='b') {
			ans_1++;
		}
		else if (i+1<=n&&s[i]=='o'&&s[i+1]=='y') {
			ans_1++;
			i+=1;
		}
		else if (i<=n&&s[i]=='o') {
			ans_1++;
		}
		else if (i<=n&&s[i]=='y') {
			ans_1++;
		}
		if (i+3<=n&&s[i]=='g'&&s[i+1]=='i'&&s[i+2]=='r'&&s[i+3]=='l') {
			ans_2++;
			i+=3;
		}
		else if (i+2<=n&&s[i]=='g'&&s[i+1]=='i'&&s[i+2]=='r') {
			ans_2++;
			i+=2;
		}
		else if (i+1<=n&&s[i]=='g'&&s[i+1]=='i') {
			ans_2++;
			i++;
		}
		else if (i<=n&&s[i]=='g') {
			ans_2++;
		}
		else if (i+2<=n&&s[i]=='i'&&s[i+1]=='r'&&s[i+2]=='l') {
			ans_2++;
			i+=2;
		}
		else if (i+1<=n&&s[i]=='i'&&s[i+1]=='r') {
			ans_2++;
			i++;
		}
		else if (i<=n&&s[i]=='i') {
			ans_2++;
		}
		else if (i+1<=n&&s[i]=='r'&&s[i+1]=='l') {
			ans_2++;
			i++;
		}
		else if (i<=n&&s[i]=='r') {
			ans_2++;
		}
		else if (i<=n&&s[i]=='l') {
			ans_2++;
		}
	}
	cout<<ans_1<<endl<<ans_2<<endl;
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