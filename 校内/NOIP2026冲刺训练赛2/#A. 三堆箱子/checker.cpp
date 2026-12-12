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
constexpr int N=5000+5,MAX=1e18;
int n,m,a[N],b[N],t1;
struct node{int l,r;}e[N];
stack<int>q[4];
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++){
		cin>>a[i];
		q[1].push(a[i]);
	}
	cin>>t1;
	if(t1>m){
		cout<<"WA"<<endl;
		return;
	}
	for(int i=1;i<=t1;i++)cin>>e[i].l>>e[i].r;
//	cout<<"--------------------------------------------------------------"<<endl;
//	cout<<n<<" "<<m<<endl;
//	for(int i=1;i<=n;i++)cout<<a[i]<<" ";
//	cout<<endl;
//	cout<<t1<<endl;
//	for(int i=1;i<=t1;i++)cout<<e[i].l<<" "<<e[i].r<<endl;
//	cout<<"--------------------------------------------------------------"<<endl;
	for(int i=1;i<=t1;i++){
		if(q[e[i].l].empty()){
			cout<<"RE"<<endl;
			return;
		}
		int s=q[e[i].l].top();
		q[e[i].l].pop();
		q[e[i].r].push(s);
//		cout<<s<<" ";
	}
//	cout<<endl;
	int s=1e18;
	if(q[1].size()!=n){
		cout<<"WA"<<endl;
		return;
	}
	while(!q[1].empty()){
		if(q[1].top()>s){
			cout<<"WA"<<endl;
			return;
		}
		s=q[1].top();
		q[1].pop();
	}
	cout<<"AC"<<endl;
}
/*
4 1000
1 2 3 4 
10
1 3
1 3
1 2
1 2
2 1
2 3
3 1
3 1
3 2
2 1
*/
signed main() {
	freopen("three.out","r",stdin);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int T=1;
	// cin>>T;
	while (T--){solve();}
	return 0;
}
