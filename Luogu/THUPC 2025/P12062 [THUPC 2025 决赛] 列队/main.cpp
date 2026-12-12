#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=2e5+5,B=1000;
int n,m,q,false_sum;
vector<int>P[N],vis[N],val[N];
int get_val(int x,int y){
    if((y!=1&&P[x][y-1]>P[x][y])||(y!=m&&P[x][y]>P[x][y+1]))return 1;
    return 0;
}
void add_chk(int x,int y){
    if(y!=1&&!vis[x][y-1]){
        vis[x][y-1]=1;
        false_sum-=val[x][y-1];
        val[x][y-1]=get_val(x,y-1);
        false_sum+=val[x][y-1];
    }
    if(y!=m&&!vis[x][y+1]){
        vis[x][y+1]=1;
        false_sum-=val[x][y+1];
        val[x][y+1]=get_val(x,y+1);
        false_sum+=val[x][y+1];
    }
    if(!vis[x][y]){
        vis[x][y]=1;
        false_sum-=val[x][y];
        val[x][y]=get_val(x,y);
        false_sum+=val[x][y];
    }
}
void red_chk(int x,int y){
    if(y!=1)vis[x][y-1]=0;
    if(y!=m)vis[x][y+1]=0;
    vis[x][y]=0;
}
int F[N],cnt[B+5][N],Ccnt[B+5][N],id[N],sum_B,len[B+5],L[B+5],R[B+5];
void build(){
    int lent=B;
    for(int l=1,i=1;l<=n*m;l+=lent,i++){
        sum_B++;
        for(int j=1;j<=n;j++)cnt[i][j]=cnt[i-1][j];
        for(int j=1;j<=m;j++)Ccnt[i][j]=Ccnt[i-1][j];
        int r=min(l+lent-1,n*m);
        len[i]=r-l+1;L[i]=l;R[i]=r;
        for(int j=l;j<=r;j++){
            id[j]=i;
            cnt[i][F[j]]++;
            Ccnt[i][cnt[i][F[j]]]++;
        }
    }
}
void modify(int a,int b){
    if(a==b)return;
    if(a>b)swap(a,b);
    int id_a=id[a],id_b=id[b];
    if(id_a==id_b){
        swap(F[a],F[b]);
        return;
    }
    for(int i=id_a;i<id_b;i++){
        Ccnt[i][cnt[i][F[a]]]--;
        cnt[i][F[a]]--;
        cnt[i][F[b]]++;
        Ccnt[i][cnt[i][F[b]]]++;
    }
    swap(F[a],F[b]);
}
int get_ans(int x,int y){
    int id=1;
    while(id<=sum_B&&Ccnt[id][y]<x)id++;
    int val=Ccnt[id-1][y];
    int R=1,r=L[id];
    while(R<=len[id]){
        cnt[id-1][F[r]]++;
        if(cnt[id-1][F[r]]==y)val++;
        if(val==x)break;
        R++;r++;
    }
    int ans=r;
    r=L[id];
    for(int i=1;i<=R;i++){
        cnt[id-1][F[r]]--;
        r++;
    }
    return ans;
}
void solve(int c_){
    cin>>n>>m>>q;
    for(int i=1;i<=n;i++){
        P[i].assign(m+5,0);
        vis[i].assign(m+5,0);
        val[i].assign(m+5,0);
        for(int j=1;j<=m;j++){
            cin>>P[i][j];
            F[P[i][j]]=i;
        }
    }
    build();
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            false_sum+=(val[i][j]=get_val(i,j));
    for(int i=1;i<=q;i++){
        int opt,x_1,y_1,x_2,y_2,x,y;
        cin>>opt;
        if(opt==1){
            cin>>x_1>>y_1>>x_2>>y_2;
            modify(P[x_1][y_1],P[x_2][y_2]);
            swap(P[x_1][y_1],P[x_2][y_2]);
            add_chk(x_1,y_1);add_chk(x_2,y_2);
            red_chk(x_1,y_1);red_chk(x_2,y_2);
        }
        else{
            cin>>x>>y;
            if(!false_sum){
                cout<<P[x][y]<<endl;
                continue;
            }
            cout<<get_ans(x,y)<<endl;
        }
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