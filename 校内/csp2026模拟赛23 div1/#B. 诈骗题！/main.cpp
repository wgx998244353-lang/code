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
constexpr int N=2e7+5;
int n,m,t1,a[125],q[35];
struct node{int x,y;}e[125];
inline void solve() {
	t1=0;
	cin>>n;
	if (n<=120) {
		cout<<n<<endl;
		for (int i=0;i<n;i++)cout<<"0 "<<i<<endl;
		return;
	}
	a[0]=0;q[0]=0;
	a[1]=(a[0]^a[0])+1;q[1]=1;
	e[++t1]={0,0};
	a[2]=(a[0]^a[1])+1;
	e[++t1]={0,1};
	a[3]=(a[0]^a[2])+1;q[2]=3;
	e[++t1]={0,2};
	a[4]=(a[0]^a[3])+1;
	e[++t1]={0,3};
	a[5]=(a[2]^a[4])+1;q[3]=5;
	e[++t1]={2,4};
	a[6]=(a[2]^a[5])+1;
	e[++t1]={2,5};
	for (int i=3;i<=29;i++) {
		a[i*3-2]=(a[0]^a[i*3-4])+1;
		if (a[i*3-2]>n)break;
		e[++t1]={0,i*3-4};
		a[i*3-1]=(a[i*3-3]^a[i*3-2])+1;
		if (a[i*3-1]>n)break;
		q[i+1]=i*3-1;
		e[++t1]={i*3-3,i*3-2};
		a[i*3]=(a[2]^a[i*3-1])+1;
		if (a[i*3]>n)break;
		e[++t1]={2,i*3-1};
	}
	// for (int i=0;i<=90;i++) {
	// 	for (int j=29;j>=0;j--)
	// 		if (a[i]&(1ll<<j))cout<<1;
	// 		else cout<<0;
	// 	cout<<endl;
	// }
	int id=0;
	// for (int i=0;i<=29;i++)cout<<i<<" "<<q[i]<<" "<<a[q[i]]+1<<endl;
	for (int i=29;i>=0;i--)
		if ((1ll<<i)&n) {
			t1++;
			e[t1]={q[i],id};
			a[t1]=(a[q[i]]^a[id])+1;
			id=t1;
		}
	cout<<t1<<endl;
	for (int i=1;i<=t1;i++)cout<<e[i].x<<" "<<e[i].y<<endl;
}
/*
0000000 0
0000001 1
0000010 2
0000011 3
0000100 4
0000111 5
0000110 6

0001000 7 0 5
0001111 8
0001110 9
0010000 10
0011111 11
0011110 12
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