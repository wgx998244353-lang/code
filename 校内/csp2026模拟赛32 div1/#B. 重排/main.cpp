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
int n,t1,t2;
char stk_1[N],stk_2[N];
inline void solve() {
	t1=t2=0;
	cin>>n;
	for (int i=1;i<=n;i++) {
		char c;
		cin>>c;
		string at;
		if (t1>=2) {
			at+=stk_1[t1-1];
			at+=stk_1[t1];
			at+=c;
		}
		else at="???";
		if (at=="KXP"||at=="XPK"||at=="PKX")t1-=2;
		else stk_1[++t1]=c;
	}
	for (int i=1;i<=n;i++) {
		char c;
		cin>>c;
		string at;
		if (t2>=2) {
			at+=stk_2[t2-1];
			at+=stk_2[t2];
			at+=c;
		}
		else at="???";
		if (at=="KXP"||at=="XPK"||at=="PKX")t2-=2;
		else stk_2[++t2]=c;
	}
	if (t1==t2) {
		bool flag=true;
		for (int i=1;i<=t1;i++)
			if (stk_1[i]!=stk_2[i]) {
				flag=false;
				break;
			}
		if (flag)cout<<"YE5"<<endl;
		else cout<<"N0"<<endl;
		return;
	}
	cout<<"N0"<<endl;
}
/*
*/
signed main() {
	freopen("replace.in","r",stdin);
	freopen("replace.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	cin>>T;
	while (T--){solve();}
	return 0;
}