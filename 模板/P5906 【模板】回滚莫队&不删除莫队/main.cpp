#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=2e5+5,B=448;
int n,q,a[N],Ask_ans[N];
struct dic{int s,id;}Dic[N];
struct ask{int l,r,id;}Ask[N];
struct toge{int l,r;};
struct node{
    stack<pair<toge,pii>>stk;
    toge ans[N];
    int mx;
    void add(int x){
        stk.push({ans[a[x]],{a[x],mx}});
        ans[a[x]].l=min(ans[a[x]].l,x);
        ans[a[x]].r=max(ans[a[x]].r,x);
        mx=max(mx,ans[a[x]].r-ans[a[x]].l);
    }
    void roll(int tim){
        while(stk.size()>tim){
            pair<toge,pii>old=stk.top();
            int x=old.second.first;
            ans[x]=old.first;
            mx=old.second.second;
            stk.pop();
        }
    }
    void clear(){
        while(!stk.empty()){
            pair<toge,pii>old=stk.top();
            int x=old.second.first;
            ans[x]=old.first;
            mx=old.second.second;
            stk.pop();
        }
    }
}Node;
void solve(int c_){
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>Dic[i].s;
        Dic[i].id=i;
    }
    sort(Dic+1,Dic+n+1,[](const dic &a,const dic &b){
        return a.s<b.s;
    });
    Dic[0].s=1e18;Dic[0].id=0;
    a[0]=0;
    for(int i=1;i<=n;i++){
        a[Dic[i].id]=a[Dic[i-1].id];
        if(Dic[i].s!=Dic[i-1].s)a[Dic[i].id]++;
    }
    for(int i=1;i<=n;i++){
        Node.ans[i].l=1e18;
        Node.ans[i].r=-1e18;
    }
    cin>>q;
    for(int i=1;i<=q;i++){
        cin>>Ask[i].l>>Ask[i].r;
        Ask[i].id=i;
    }
    sort(Ask+1,Ask+q+1,[](const ask &a,const ask &b){
        int id_a=(a.l-1)/B,id_b=(b.l-1)/B;
        if(id_a!=id_b)return id_a<id_b;
        return a.r<b.r;
    });
    int now_id=1;
    for(int i=0;i<=(n-1)/B;i++){
        int L=i*B+1,R=min(n,(i+1)*B);
        Node.clear();
        int now_R=R;
        // cout<<L<<" "<<R<<endl;
        while(now_id<=q&&(Ask[now_id].l-1)/B==i){
            if(Ask[now_id].r<=R){
                int old=Node.stk.size();
                for(int j=Ask[now_id].l;j<=Ask[now_id].r;j++)Node.add(j);
                Ask_ans[Ask[now_id].id]=Node.mx;
                Node.roll(old);
            }
            else{
                while(now_R<Ask[now_id].r){
                    now_R++;
                    Node.add(now_R);
                }
                int old=Node.stk.size();
                for(int j=Ask[now_id].l;j<=R;j++)Node.add(j);
                Ask_ans[Ask[now_id].id]=Node.mx;
                Node.roll(old);
            }
            now_id++;
        }
    }
    for(int i=1;i<=q;i++)cout<<Ask_ans[i]<<endl;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int c=0,T=1;
    // cin>>c;
    // cin>>T;
    while(T--)solve(c);
    return 0;
}