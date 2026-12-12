#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
inline int qpow(int a,int b) {
	int s=1;
	while (b) {
		if (b&1){s*=a;}
		a*=a;
		b>>=1;
	}
	return s;
}
constexpr int N=5000+5;
int M,d,x,y,t1,c[N],now[N],a[15],b[15];
struct edge{int a,b;}e[N];
void exgcd(int a,int b){
	if(!b){
		d=a;
		x=1;
		y=0;
		return;
	}
	exgcd(b,a%b);
	int p=x;
	x=y;
	y=p-a/b*y;
}
inline void solve() {
	cin>>M;
	M*=6;
	t1=0;
	for (int i=2;i*i<=M;i++) {
		if (M%i==0) {
			t1++;
			e[t1].a=i;
		}
		while (M%i==0) {
			M/=i;
			e[t1].b++;
		}
	}
	if (M!=1) {
		t1++;
		e[t1]={M,1};
	}
	c[1]=1;
	for (int i=2;i<=t1;i++)c[i]=c[i-1]*3;
	int mn=4e18;
	for (int i=0;i<=(c[t1]*3-1);i++) {
		int kt=i;
		for (int j=t1;j>=1;j--) {
			now[j]=kt/c[j];
			kt%=c[j];
		}
		a[1]=a[2]=a[3]=1;
		for (int j=1;j<=t1;j++)
			if (now[j]==0)a[1]*=qpow(e[j].a,e[j].b);
			else if (now[j]==1)a[2]*=qpow(e[j].a,e[j].b);
			else a[3]*=qpow(e[j].a,e[j].b);
		if (a[3]%2==0)continue;
		b[1]=0;
		b[2]=a[2]-1;
		b[3]=(a[3]-1)/2;
		__int128 g=b[1],h=a[1];
		for(int j=2;j<=3;j++){
			exgcd(h,a[j]);
			g=x*(b[j]-g)/d*h+g;
			h=h*a[j]/d;
			g=(g%h+h)%h;
		}
		int ans=(int)((g%h+h)%h);
		if (ans!=0)mn=min(mn,ans);
	}
	cout<<mn<<endl;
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