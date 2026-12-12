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
int n,a[N],b[N],d[N];
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		d[i]=a[i];
	}
	for (int i=1;i<=n;i++)cin>>b[i];
	int id_1=0,id_2=0;
	for (int i=1;i<=n;i++)
		if (a[i]!=b[i]) {
			id_1=i;
			break;
		}
	for (int i=n;i>=1;i--)
		if (a[i]!=b[i]) {
			id_2=i;
			break;
		}
	if (!id_1) {
		cout<<"Yes"<<endl;
		return;
	}
	if (id_1==id_2) {
		cout<<"No"<<endl;
		return;
	}
	int x=a[id_1];
	for (int i=id_1+1;i<=id_2;i++)a[i-1]=a[i];
	a[id_2]=x;
	bool flag=true;
	for (int i=1;i<=n;i++)
		if (a[i]!=b[i]) {
			flag=false;
			break;
		}
	if (flag) {
		cout<<"Yes"<<endl;
		return;
	}
	flag=true;
	for (int i=1;i<=n;i++)a[i]=d[i];
	x=a[id_2];
	for (int i=id_2-1;i>=id_1;i--)a[i+1]=a[i];
	a[id_1]=x;
	// for (int i=1;i<=n;i++)cout<<a[i]<<" ";
	// cout<<endl;
	for (int i=1;i<=n;i++)
		if (a[i]!=b[i]) {
			flag=false;
			break;
		}
	if (flag) {
		cout<<"Yes"<<endl;
		return;
	}
	cout<<"No"<<endl;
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