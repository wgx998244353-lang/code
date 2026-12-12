::::warning[观前提示]
作者的代码常数巨大，在经历多次调试块长后才通过，所以代码仅供参考。
::::

## 思路

首先这个题目如果是 01 矩阵的话，我们可以观察到一个很明显的性质，我们最多进行 2 次重排操作，那么这个能不能代入到这道题中呢？

这里需要用到一个小的技巧，我们可以用 $x$ 这个数，将这个题中的矩阵变为 01 矩阵，即将小于等于 $x$ 的数看为 0，大于 $x$ 的看为 1，此时我们就会发现该性质仍然成立。

然后我们可以将进行 1 次操作，2 次操作和 0 次操作分为两种不同的查询，对于进行 1 次操作的情况进行 2 次操作会得到一样的结果，可以看成同一种情况。

对于第一种情况，进行 0 次操作即对于矩阵的每一行都是按照顺序排列，对于这种情况我们可以直接统计不满足当前条件的格子的数量，如果为 0，就是进行 0 操作，直接输出当前格子里面的数就可以了。

对于第二种情况，这种情况相对复杂，我们先来观察一下，由于从题目中每次都是小到大重排，所以我们会发现第一次重排时我们第 $y$ 列当中的数都是当前行的第 $y$ 小值，对于列重排时第 $x$ 行当中的数都是当前列的第 $x$ 小值。

那么对于求的位置为 $(x,y)$ 的值就是每行前 $y$ 小的第 $x$ 小。令 $f_i$ 为数值为 $i$ 的数所在的行，我们将这个问题再转化一下变为找到最小的 $i$ 使得从 $f_1$ 到 $f_i$ 出现的行编号次数大于等于 $y$ 的至少有 $x$ 个。

对于这一问题我们可以很自然的想到分块上去，我们可以维护两个数组 $cnt_{i,j}$ 和 $Ccnt_{i,j}$，$cnt_{i,j}$ 表示在前 $i$ 个块中第 $j$ 行出现了几次，$Ccnt_{i,j}$ 表示对于前 $i$ 个块中出现次数大于等于 $j$ 的有几个。

修改过程和查询过程直接对于每个块暴力做即可。

::::success[Code]
```cpp
#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
constexpr int N=2e5+5,B=5000;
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
```
::::