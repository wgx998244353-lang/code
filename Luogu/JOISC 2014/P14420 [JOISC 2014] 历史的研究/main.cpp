#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=2e5+5,B=448;
int n,q,Ask_ans[N];
struct dic{int x,val,id;}Dic[N];
struct ask{int l,r,id;}Ask[N];
struct toge{int l,r;};
struct node{
    stack<pair<int,pii>>stk;
    int ans[N],mx;
    void add(int x){
        stk.push({ans[Dic[x].x],{Dic[x].x,mx}});
        ans[Dic[x].x]++;
        mx=max(mx,ans[Dic[x].x]*Dic[x].val);
    }
    void roll(int tim){
        while(stk.size()>tim){
            pair<int,pii>old=stk.top();
            int x=old.second.first;
            ans[x]=old.first;
            mx=old.second.second;
            stk.pop();
        }
    }
    void clear(){
        while(!stk.empty()){
            pair<int,pii>old=stk.top();
            int x=old.second.first;
            ans[x]=old.first;
            mx=old.second.second;
            stk.pop();
        }
    }
}Node;
void solve(int c_){
    cin>>n>>q;
    for(int i=1;i<=n;i++){
        cin>>Dic[i].val;
        Dic[i].id=i;
    }
    sort(Dic+1,Dic+n+1,[](const dic &a,const dic &b){
        return a.val<b.val;
    });
    Dic[0].val=1e18;Dic[0].id=0;
    Dic[0].x=0;
    for(int i=1;i<=n;i++){
        Dic[i].x=Dic[i-1].x;
        if(Dic[i].val!=Dic[i-1].val)Dic[i].x++;
    }
    sort(Dic+1,Dic+n+1,[](const dic &a,const dic &b){
        return a.id<b.id;
    });
    for(int i=1;i<=n;i++)Node.ans[i]=0;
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