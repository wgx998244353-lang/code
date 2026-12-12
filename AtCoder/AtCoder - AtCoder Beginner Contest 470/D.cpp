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
int n,q,q1[N],q2[N];
inline void solve() {
	cin>>n>>q;
	for (int i=1;i<=n;i++) {
		cin>>q1[i];
		q2[q1[i]]=i;
	}
	int iq=0;
	for (int i=1;i<=q;i++) {
		int op,x,y;
		cin>>op;
		if (op==1) {
			cin>>x>>y;
			if (!iq) {
				swap(q1[x],q1[y]);
				swap(q2[q1[x]],q2[q1[y]]);
			}
			else {
				swap(q2[x],q2[y]);
				swap(q1[q2[x]],q1[q2[y]]);
			}
		}
		else iq^=1;
	}
	if (iq==0) {
		for (int i=1;i<=n;i++)cout<<q1[i]<<" ";
		cout<<endl;
	}
	else {
		for (int i=1;i<=n;i++)cout<<q2[i]<<" ";
		cout<<endl;
	}
}
/*
2 1 3 5 4
2 1 3 5 4

1 2 4
2 5 3 1 4

2
4 1 3 5 2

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