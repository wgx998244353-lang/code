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
constexpr int N=8e3+5;
char s1[1000001],s2[1000001];
int q,nxt[1000001],m,n,t1,g[1000001];
void f(){
	int j=0;
	m=strlen(s2+1);
	for(int i=2;i<=m;i++){
		while(j>0&&s2[j+1]!=s2[i])j=nxt[j];
		if(s2[j+1]==s2[i])j++;
		nxt[i]=j;
	}
}
void t(){
	int j=0;
	n=strlen(s1+1);
	for(int i=1;i<=n;i++){
		while(j>0&&s2[j+1]!=s1[i])j=nxt[j];
		if(s2[j+1]==s1[i])j++;
		if(j==m){
			g[++t1]=i-m+1;
			j=nxt[j];
		}
	}
}
inline void solve() {
	cin>>q;
	t1=0;
	for(int i=1;i<=m;i++)nxt[i]=0;
	scanf("%s%s",s1+1,s2+1);
	f();t();
	// for (int i=1;i<=t1;i++)cout<<g[i]<<" ";
	// cout<<endl;
	g[t1+1]=1e18;
	for (int i=1;i<=q;i++) {
		int l,r;
		cin>>l>>r;
		int L=1,R=t1+1;
		while (L<R) {
			int mid=(L+R)/2;
			if (l>g[mid])L=mid+1;
			else R=mid;
		}
		// cout<<L<<" "<<g[L]<<endl;
		if (g[L]+m-1<=r)cout<<"Yes"<<endl;
		else cout<<"No"<<endl;
	}
}
/*
8

1-2-3-4-5-6-7-8-9
 5 4 9 2 3 6 1 4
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