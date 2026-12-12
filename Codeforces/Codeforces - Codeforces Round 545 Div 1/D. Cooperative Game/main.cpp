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
constexpr int N=10+5;
int sum;
string d[N];
inline void solve() {
	while (true) {
		cout<<"next 0 1"<<endl;
		cout.flush();
		cin>>sum;
		for (int i=1;i<=sum;i++)cin>>d[i];
		cout<<"next 0"<<endl;
		cout.flush();
		cin>>sum;
		for (int i=1;i<=sum;i++)cin>>d[i];
		if (sum==2)break;
	}
	//笑话：推式子推到一半把c当成t了
	while (true) {
		cout<<"next 0 1 2 3 4 5 6 7 8 9"<<endl;
		cout.flush();
		cin>>sum;
		for (int i=1;i<=sum;i++)cin>>d[i];
		if (sum==1) {
			cout<<"done"<<endl;
			cout.flush();
			return;
		}
	}
}
/*
 *考虑最终确定终点与相遇的关系
 *令一队点每次移动1步，令一队每次移动2步。（龟兔赛跑算法思想）
 *则最终相遇必定在环上
 *k-t≡2*k-t (mod c)
 *0≡k (mod c)
 *第一次相遇k=c
 *令超出链的长度为x，则链长t=c-x，剩余环长为c-x，同时移动则最终于终点相遇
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