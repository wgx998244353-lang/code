#define main oldmain
#include "fix.cpp"
#undef main
long long brute(){
    long long ans=0;
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++){
        int mx=0;for(int k=i;k<=j;k++)mx=max(mx,a[k]);
        if(((a[i]&a[j])==a[i])||((a[i]&a[j])==a[j]))ans+=mx;
    }
    return ans%mod;
}
int main(){
    mt19937 rng(7);
    for(int tc=0;tc<300;tc++){
        n=1+rng()%30;
        for(int i=1;i<=n;i++)a[i]=rng()%(1<<14);
        long long f=get_ans(1,n),b=brute();
        if(f!=b){cout<<"BAD "<<n<<" "<<f<<" "<<b<<"\n";for(int i=1;i<=n;i++)cout<<a[i]<<' ';cout<<"\n";return 0;}
    }
    cout<<"all ok\n";
}
