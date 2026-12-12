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
constexpr int N=5e5+5;
int n,k,a[N],p[N];
string s;
int manacher(string t) {
	int len=(int)t.size(),m=0;
	for (int i=0;i<len;i++) {
		a[++m]=26;
		a[++m]=t[i]-'a';
	}
	a[++m]=26;
	int L=-1e18,M=-1e18,R=-1e18;
	for(int i=1;i<=m;i++){
		if(R<i)p[i]=0;
		else{
			//M-k=i-M
			//M*2-i=k;
			int k=M*2-i;
			p[i]=min(p[k],k-L);
		}
		while(i-p[i]+1>1&&i+p[i]-1<m&&a[i-p[i]]==a[i+p[i]])p[i]++;
		if(i+p[i]-1>R){
			R=i+p[i]-1;
			M=i;
			L=i-p[i]+1;
		}
	}
	int ans=0;
	// for (int i=1;i<=m;i++) {
	// 	if (a[i]!=26)putchar(a[i]+'a');
	// 	else putchar('@');
	// }
	// putchar('\n');
	// for (int i=1;i<=m;i++) {
	// 	write(p[i]);
	// 	putchar(' ');
	// }
	// putchar('\n');
	for (int i=1;i<=m;i++)ans=add(ans,p[i]/2);
	return ans;
}
inline void solve() {
	n=read();k=read();
	cin>>s;
	int S_1=manacher(s),S_2=manacher(s+s),S_3=manacher(s+s+s);
	// write(S_1);
	// putchar('\n');
	// write(S_2);
	// putchar('\n');
	write(add(S_1,add(mul(k-1,red(S_2,S_1)),mul(mul(mul(k-2,k-1),qpow(2,mod-2)),add(red(S_3,mul(2,S_2)),S_1)))));
	putchar('\n');
}
/*

*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	T=read();
	while (T--){solve();}
	return 0;
}