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
		a=mul(a,a);
		b>>=1;
	}
	return s;
}
constexpr int N=40+5;
int n,a[N],b[N][N],l[N],w[N][N],now[N];
vector<pii>f[N];
pii getmin(pii A,pii B) {
	if (A.first<B.first)return A;
	if (A.first>B.first)return B;
	return {A.first,A.second+B.second};
}
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)cin>>a[i];
	for (int i=0;i<=n;i++) {
		for (int j=i+1;j<=n;j++)b[i][++l[i]]=a[j];
		b[i][++l[i]]=n+1;
		sort(b[i]+1,b[i]+l[i]+1);
		w[i][1]=1;
		for (int j=1;j<=l[i];j++)w[i][j+1]=w[i][j]*(b[i][j]-b[i][j-1]);
		f[i].assign(w[i][l[i]+1],{(int)1e18,0});
	}
	f[0][0]={0,1};
	for (int i=0;i<n;i++) {
		int id=0;
		for (int j=1;j<=l[i];j++)
			if (b[i][j]==a[i+1]) {
				id=j;
				break;
			}
		for (int j=0;j<(int)f[i].size();j++) {
			int t=j,val=0;
			for (int k=l[i];k>=1;k--) {
				now[k]=t/w[i][k];
				t%=w[i][k];
			}
			for (int k=id+1;k<=l[i];k++)val+=now[k];
			int A=0,B=0;
			for (int k=1;k<id;k++)A+=now[k]*w[i+1][k];
			for (int k=id+2;k<=l[i];k++)A+=now[k]*w[i+1][k-1];
			B=A;
			A+=(now[id]+now[id+1])*w[i+1][id];
			B+=(now[id]+now[id+1]+1)*w[i+1][id];
			f[i+1][A]=getmin(f[i+1][A],f[i][j]);
			f[i+1][B]=getmin(f[i+1][B],{f[i][j].first+val,f[i][j].second});
		}
	}
	for (int i=1;i<=n;i++)cout<<f[n][i].first<<" "<<f[n][i].second<<endl;
}
/*
*/
signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}