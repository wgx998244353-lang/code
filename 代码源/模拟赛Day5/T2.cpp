#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int mod=998244353;
inline int read(){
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
void write(int x){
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
int n,a[N],b[N],c[N],qt[N],t1;
map<int,int>d;
set<int>st;
stack<int>q;
inline void solve() {
	cin>>n;
	for (int i=1;i<=n;i++) {
		cin>>a[i];
		d[a[i]]=i;
		st.insert(a[i]);
	}
	for (int i=1;i<=n;i++)cin>>b[i];
	int ans=0;
	for (int i=1;i<=n;i++)ans+=abs(a[i]-b[i]);
	cout<<ans<<endl;
	int dt=0;
	for (int i=1;i<=n;i++) {
		if (b[i]<a[i]) {
			cout<<i<<" ";
			st.erase(a[i]);
		}
		else {
			dt=i;
			break;
		}
	}
	for (int i=dt;i<=n;i++) {
		q.push(i);
		while (!q.empty()) {
			int i_=q.top();
			auto it=st.upper_bound(b[i_]);
			int mn=1e18,id=-1;
			if (it!=st.begin()) {
				auto it_=it;
				it_--;
				if (mn>b[i_]-*it_) {
					mn=b[i_]-*it_;
					id=*it_;
				}
			}
			if (it!=st.end()) {
				auto it_=it;
				if (mn>*it_-b[i_]) {
					mn=*it_-b[i_];
					id=*it_;
				}
			}
			if (d[id]==i_) {
				cout<<q.top()<<" ";
				q.pop();
				st.erase(id);
			}
			else break;
		}
	}
	cout<<endl;
}
/*

*/
signed main() {
	// freopen("Bonfire.in","r",stdin);
	// freopen("Bonfire.out","w",stdout);
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	// cout.tie(nullptr);
	int T=1;
	// T=read();
	while (T--){solve();}
	return 0;
}