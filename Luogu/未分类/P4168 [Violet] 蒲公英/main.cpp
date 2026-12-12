#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=4e4+5,M=5e4+5,B=200;
struct node_ans{
    int sum,val;
    bool operator < (const node_ans &a) const {
        if(sum!=a.sum)return sum<a.sum;
        return val>a.val;
    }
    bool operator > (const node_ans &a) const {
        if(sum!=a.sum)return sum>a.sum;
        return val<a.val;
    }
};
struct dic{int new_val,old_val,id;};
int n,m,cnt[N],id[N];
int sum_B,s[B+5][N],L[B+5],R[B+5],len[B+5];
node_ans p[B+5][B+5];
dic Dic[N];
void init(){
    int lent=(int)sqrtl(n);
    for(int l=1,i=1;l<=n;l+=lent,i++){
        sum_B++;
        int r=min(l+lent-1,n);
        for(int j=1;j<=n;j++)s[i][j]=s[i-1][j];
        for(int j=l;j<=r;j++){
            s[i][Dic[j].new_val]++;
            id[j]=i;
        }
        L[i]=l;R[i]=r;len[i]=r-l+1;
    }
    for(int l=1,i=1;l<=n;l+=lent,i++){
        node_ans ans={0,0};
        for(int r=l;r<=n;r++){
            cnt[Dic[r].new_val]++;
            ans=max(ans,{cnt[Dic[r].new_val],Dic[r].old_val});
            if(R[id[r]]==r)p[i][id[r]]=ans;
        }
        for(int j=1;j<=n;j++)cnt[j]=0;
    }
}
void solve(int c_){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>Dic[i].old_val;
        Dic[i].id=i;
    }
    sort(Dic+1,Dic+n+1,[](const dic &a,const dic &b){
        return a.old_val<b.old_val;
    });
    Dic[1].new_val=1;
    for(int i=2;i<=n;i++){
        Dic[i].new_val=Dic[i-1].new_val;
        if(Dic[i].old_val!=Dic[i-1].old_val)Dic[i].new_val++;
    }
    sort(Dic+1,Dic+n+1,[](const dic &a,const dic &b){
        return a.id<b.id;
    });
    init();
    int last_ans=0;
    for(int i=1;i<=m;i++){
        int l,r;
        cin>>l>>r;
        l=((l+last_ans-1)%n)+1;
        r=((r+last_ans-1)%n)+1;
        if(l>r)swap(l,r);
        int id_l=id[l],id_r=id[r];
        if(id_l==id_r){
            node_ans ans={0,0};
            for(int j=l;j<=r;j++){
                cnt[Dic[j].new_val]++;
                ans=max(ans,{cnt[Dic[j].new_val],Dic[j].old_val});
            }
            cout<<ans.val<<endl;
            last_ans=ans.val;
            for(int j=l;j<=r;j++)cnt[Dic[j].new_val]=0;
            continue;
        }
        id_l++;id_r--;
        node_ans ans={0,0};
        if(id_l<=id_r)ans=p[id_l][id_r];
        for(int j=l;j<=R[id_l-1];j++){
            if(!cnt[Dic[j].new_val])cnt[Dic[j].new_val]=((id_l>id_r)?0:s[id_r][Dic[j].new_val]-s[id_l-1][Dic[j].new_val]);
            cnt[Dic[j].new_val]++;
            ans=max(ans,{cnt[Dic[j].new_val],Dic[j].old_val});
        }
        for(int j=L[id_r+1];j<=r;j++){
            if(!cnt[Dic[j].new_val])cnt[Dic[j].new_val]=((id_l>id_r)?0:s[id_r][Dic[j].new_val]-s[id_l-1][Dic[j].new_val]);
            cnt[Dic[j].new_val]++;
            ans=max(ans,{cnt[Dic[j].new_val],Dic[j].old_val});
        }
        cout<<ans.val<<endl;
        last_ans=ans.val;
        for(int j=l;j<=R[id_l-1];j++)cnt[Dic[j].new_val]=0;
        for(int j=L[id_r+1];j<=r;j++)cnt[Dic[j].new_val]=0;
    }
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
/*
*/