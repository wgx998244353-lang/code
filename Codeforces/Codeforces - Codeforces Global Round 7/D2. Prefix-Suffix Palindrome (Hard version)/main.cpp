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
constexpr int N=1e6+5;
string s;
int n,a[N*2],m,p[N*2];
vector<int>e[N*2],f[N*2];
inline void solve() {
	for (int i=0;i<=m;i++) {
		e[i].clear();
		f[i].clear();
	}
	m=0;
	cin>>s;
	n=s.size();
	s=" "+s;
	for(int i=1;i<=n;i++){
		a[++m]=26;
		a[++m]=s[i]-'a';
	}
	a[++m]=26;
	// for (int i=1;i<=m;i++)
	// 	if (a[i]==26)cout<<"#";
	// 	else cout<<char(a[i]+'a');
	// cout<<endl;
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
		e[i-p[i]+1].push_back(i+p[i]-1);
		f[i+p[i]-1].push_back(i-p[i]+1);
		// cout<<i-p[i]+1<<" "<<i<<" "<<i+p[i]-1<<endl;
		// if (i+p[i]-1==n)cout<<i-p[i]+1<<" "<<i<<endl;
	}
	int mx_=0;
	for (int i=0;i<(int)e[1].size();i++)mx_=max(mx_,e[1][i]);
	for(int i=1;i<=m/2;i++) {
		if (a[i]!=a[m-i+1])break;
		for (int j=0;j<(int)e[i+1].size();j++) {
			int q=e[i+1][j];
			if (q>=m-i+1)continue;
			mx_=max(mx_,i+q);
		}
	}
	// cout<<mx_<<endl;
	for (int i=0;i<(int)e[m].size();i++)mx_=max(mx_,m-f[m][i]+1);
	for(int i=1;i<=m/2;i++) {
		if (a[i]!=a[m-i+1])break;
		for (int j=0;j<(int)f[m-i].size();j++) {
			int q=f[m-i][j];
			if (i>=q)continue;
			mx_=max(mx_,i+(m-q+1));
		}
	}
	for (int i=0;i<(int)e[1].size();i++)
		if (mx_==e[1][i]) {
			for (int j=1;j<=mx_;j++)
				if (a[j]!=26)cout<<char('a'+a[j]);
			cout<<endl;
			return;
		}
	for(int i=1;i<=m/2;i++) {
		if (a[i]!=a[m-i+1])break;
		for (int j=0;j<(int)e[i+1].size();j++) {
			int q=e[i+1][j];
			if (q>=m-i+1)continue;
			if (mx_==i+q) {
				for (int k=1;k<=q;k++)
					if (a[k]!=26)cout<<char('a'+a[k]);
				for (int k=m-i+1;k<=m;k++)
					if (a[k]!=26)cout<<char('a'+a[k]);
				cout<<endl;
				return;
			}
		}
	}
	for (int i=0;i<(int)f[m].size();i++)
		if (mx_==m-f[m][i]+1) {
			for (int j=m-mx_+1;j<=m;j++)
				if (a[j]!=26)cout<<char('a'+a[j]);
			cout<<endl;
			return;
		}
	for(int i=1;i<=m/2;i++) {
		if (a[i]!=a[m-i+1])break;
		for (int j=0;j<(int)f[m-i].size();j++) {
			int q=f[m-i][j];
			if (i>=q)continue;
			if (mx_==i+(m-q+1)) {
				for (int k=1;k<=i;k++)
					if (a[k]!=26)cout<<char('a'+a[k]);
				for (int k=q;k<=m;k++)
					if (a[k]!=26)cout<<char('a'+a[k]);
				cout<<endl;
				return;
			}
		}
	}
}
/*
aaaabb
bbaaaa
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