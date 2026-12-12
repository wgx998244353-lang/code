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
int n,m,s[N],a[N],len,st[N][21];
int ans(int l,int r) {
	int lg=(int)log2(r-l+1);
	return max(st[l][lg],st[r-(1ll<<lg)+1][lg]);
}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {
		cin>>len;
		for (int j=1;j<=len;j++) {
			cin>>a[j];
			st[j][0]=a[j];
		}
		for (int j=1;j<=20;j++)
			for (int k=1;k+(1ll<<j)-1<=len;k++)
				st[k][j]=max(st[k][j-1],st[k+(1ll<<(j-1))][j-1]);
		if (len+1<=m-len) {
			int td=max(0ll,ans(1,len));
			s[len+1]+=td;
			s[m-len+1]-=td;
			for (int j=1;j<=len;j++) {
				td=max(0ll,ans(1,j));
				s[j]+=td;
				s[j+1]-=td;
			}
			for (int j=m-len+1;j<=m;j++) {
				td=max(0ll,ans(j-m+len,len));
				s[j]+=td;
				s[j+1]-=td;
			}
		}
		else {
			for (int j=1;j<=m;j++) {
				int l=0,r=0;
				if (j<=len)r=j;
				else r=len;
				if (m-len+1<=j)l=j-m+len;
				else l=1;
				int td=ans(l,r);
				if (j<=m-len)td=max(0ll,td);
				if (len+1<=j)td=max(0ll,td);
				s[j]+=td;
				s[j+1]-=td;
			}
		}
	}
	for (int i=1;i<=m;i++) {
		s[i]+=s[i-1];
		cout<<s[i]<<" ";
	}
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