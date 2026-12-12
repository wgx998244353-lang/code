#include<bits/stdc++.h>
using namespace std;
constexpr int mod=998244353,rt=3;
constexpr int N=1<<21;
int rev[N],a[N],b[N];
inline int qpow(int a,long long b) {
	long long s=1,base=a;
	while (b) {
		if (b&1)s=s*base%mod;
		base=base*base%mod;
		b>>=1;
	}
	return (int)s;
}
inline void ntt(int *f,int n,int op) {
	for (int i=0;i<n;i++)if (i<rev[i])swap(f[i],f[rev[i]]);
	for (int len=1;len<n;len<<=1) {
		int w=qpow(rt,(mod-1)/(len<<1));
		for (int i=0;i<n;i+=len<<1) {
			long long cur=1;
			for (int j=0;j<len;j++) {
				int x=f[i+j],y=(int)(cur*f[i+j+len]%mod);
				f[i+j]=x+y;if (f[i+j]>=mod)f[i+j]-=mod;
				f[i+j+len]=x-y;if (f[i+j+len]<0)f[i+j+len]+=mod;
				cur=cur*w%mod;
			}
		}
	}
	if (op==-1) {
		reverse(f+1,f+n);
		int invn=qpow(n,mod-2);
		for (int i=0;i<n;i++)f[i]=(long long)f[i]*invn%mod;
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int n,m;
	cin>>n>>m;
	for (int i=0;i<=n;i++)cin>>a[i];
	for (int i=0;i<=m;i++)cin>>b[i];
	int len=1;
	while (len<=n+m)len<<=1;
	for (int i=0;i<len;i++)rev[i]=(rev[i>>1]>>1)|((i&1)?len>>1:0);
	ntt(a,len,1);ntt(b,len,1);
	for (int i=0;i<len;i++)a[i]=(long long)a[i]*b[i]%mod;
	ntt(a,len,-1);
	for (int i=0;i<=n+m;i++)cout<<a[i]<<" ";
	cout<<endl;
	return 0;
}
