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
constexpr int N=1e7+5;
string s;
int n,vis[N],t1,a[N],vq[26],vp[10];
inline void solve() {
	cin>>s;
	n=(int)s.size();
	s=" "+s;
	for (int i=2;i<=(int)1e7;i++)
		if (!vis[i]) {
			int g=i,len=0;
			while (g) {
				a[++len]=g%10;
				g/=10;
			}
			if (len==n) {
				for (int j=0;j<26;j++)vq[j]=-1;
				for (int j=0;j<10;j++)vp[j]=-1;
				for (int j=1;j<=len/2;j++)swap(a[j],a[len-j+1]);
				bool flag=true;
				for (int j=1;j<=len;j++) {
					if (vq[s[j]-'a']==-1)vq[s[j]-'a']=a[j];
					if (vp[a[j]]==-1)vp[a[j]]=s[j]-'a';
					if (vq[s[j]-'a']!=-1&&vq[s[j]-'a']!=a[j]||vp[a[j]]!=-1&&vp[a[j]]!=s[j]-'a') {
						flag=false;
						break;
					}
				}
				if (flag) {
					cout<<i<<endl;
					return;
				}
			}
			for (int j=i*2;j<=(int)1e7;j+=i)
				vis[j]=1;
		}
	cout<<-1<<endl;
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