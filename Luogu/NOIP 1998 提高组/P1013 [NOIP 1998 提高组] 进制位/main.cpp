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
constexpr int N=15;
int n;
string s[N][N];
int ans[N];
map<char,int> mp,dt;
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++)
			cin>>s[i][j];
	for (int i=2;i<=n;i++)mp[s[1][i][0]]=i;
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++)
			if (s[i][j].size()>2) {
				cout<<"ERROR!"<<endl;
				return;
			}
	char c='@';
	for (int i=1;i<=n;i++)
		for (int j=1;j<=n;j++) {
			// if (s[i][j].size()==2)cout<<c<<" "<<s[i][j][1]<<endl;
			if (s[i][j].size()==2&&c!='@'&&c!=s[i][j][0]) {
				cout<<"ERROR!"<<endl;
				return;
			}
			if (s[i][j].size()==2)c=s[i][j][0];
		}
	if (c=='@') {
		cout<<"ERROR!"<<endl;
		return;
	}
	int sum=0;
	for (int i=2;i<=n;i++)
		if (s[i][i].size()==1&&s[i][i][0]==s[1][i][0]) {
			sum++;
			ans[0]=i;
		}
	if (sum!=1) {
		cout<<"ERROR!"<<endl;
		return;
	}
	ans[1]=mp[c];
	int h=1;
	while (h<n-2) {
		if (s[ans[1]][ans[h]].size()!=1) {
			cout<<"ERROR!"<<endl;
			return;
		}
		ans[h+1]=mp[s[ans[1]][ans[h]][0]];
		h++;
	}
	for (int i=0;i<n-1;i++)dt[s[1][ans[i]][0]]=i;
	for (int i=2;i<=n;i++)
		for (int j=2;j<=n;j++) {
			int at=dt[s[1][i][0]],bt=dt[s[j][1][0]];
			int ct=at+bt;
			if (ct>=n-1) {
				ct+=10;
				ct-=n-1;
			}
			int qt=dt[s[j][i][0]];
			if (s[j][i].size()==2)qt=qt*10+dt[s[j][i][1]];
			if (ct!=qt) {
				cout<<"ERROR!"<<endl;
				return;
			}
		}
	for (int i=2;i<=n;i++)cout<<s[1][i][0]<<"="<<dt[s[1][i][0]]<<" ";
	cout<<endl;
	cout<<n-1<<endl;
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