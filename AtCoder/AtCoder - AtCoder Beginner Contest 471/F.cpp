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
constexpr int N=2e5+5;
int n,m;
struct edge {
	string s;
	int x,dt;
}e[N];
bool cmp(edge e,edge f){return e.s.size()>f.s.size();}
bool cp1(edge e,edge f){return e.s>f.s;}
bool cp2(edge e,edge f) {
	if (e.s.size()!=f.s.size())return e.s.size()>f.s.size();
	return e.s>f.s;
}
inline void solve() {
	cin>>n>>m;
	for (int i=1;i<=n;i++) {
		string s;
		cin>>s;
		int x=0,dt=0;
		for (int j=0;j<s.size();j++)x=x*10+(int)(s[j]-'0');
		for (int j=0;j<s.size();j++) {
			if (s[j]!='0')break;
			dt++;
		}
		e[i].s=s;e[i].x=x;e[i].dt=dt;
	}
	sort(e+1,e+n+1,cmp);
	int len=m;
	while (len<n&&e[len+1].s.size()==e[m].s.size())len++;
	int mn=1e18;
	for (int i=1;i<=len;i++) {mn=min(mn,e[i].dt);}
	if (mn==0) {
		sort(e+1,e+len+1,cp1);
		for (int i=1;i<=m;i++)cout<<e[i].s;
		cout<<endl;
		return;
	}
	int mx_=0;
	for (int i=1;i<=len;i++)mx_=max(mx_,e[i].x);
	if (mx_==0) {
		int mx=0;
		for (int i=len+1;i<=n;i++)mx=max(mx,e[i].x);
		if (!mx) {
			cout<<0<<endl;
			return;
		}
		cout<<mx;
		sort(e+1,e+len+1,cp1);
		for (int i=1;i<m;i++)cout<<e[i].s;
		cout<<endl;
		return;
	}
	int dt=mn,bt=0;
	for (int i=len+1;i<=n;i++)bt=max(bt,(int)e[i].s.size()-e[i].dt);
	bt=(int)e[len].s.size()-bt;
	if (dt<bt) {
		int mx=0;
		for (int i=1;i<=len;i++)
			if (dt==e[i].dt)
				mx=max(mx,e[i].x);
		if (mx==0) {
			cout<<0<<endl;
			return;
		}
		cout<<mx;
		sort(e+1,e+len+1,cp1);
		int qtt=1;
		for (int i=1;i<=m;i++)
			if (dt!=e[i].dt||mx!=e[i].x) {
				cout<<e[i].s;
				qtt++;
				if (qtt==m)break;
			}
		cout<<endl;
		return;
	}
	else if (dt>bt) {
		int mx=0;
		for (int i=len+1;i<=n;i++)mx=max(mx,e[i].x);
		if (mx==0) {
			cout<<0<<endl;
			return;
		}
		cout<<mx;
		sort(e+1,e+len+1,cp2);
		sort(e+1,e+m,cp1);
		for (int i=1;i<m;i++)cout<<e[i].s;
		cout<<endl;
	}
	else {
		int mx_1=0;
		for (int i=1;i<=len;i++)
			if (dt==e[i].dt)
				mx_1=max(mx_1,e[i].x);
		int mx_2=0;
		for (int i=len+1;i<=n;i++)mx_2=max(mx_2,e[i].x);
		if (mx_1>mx_2) {
			if (mx_1==0) {
				cout<<0<<endl;
				return;
			}
			cout<<mx_1;
			sort(e+1,e+len+1,cp1);
			int qtt=1;
			for (int i=1;i<=m;i++)
				if (dt!=e[i].dt||mx_1!=e[i].x) {
					cout<<e[i].s;
					qtt++;
					if (qtt==m)break;
				}
			cout<<endl;
		}
		else{
			if (mx_2==0) {
				cout<<0<<endl;
				return;
			}
			cout<<mx_2;
			sort(e+1,e+len+1,cp2);
			sort(e+1,e+m,cp1);
			for (int i=1;i<m;i++)cout<<e[i].s;
			cout<<endl;
		}
	}
}
/*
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