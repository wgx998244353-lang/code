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
int n,q,a[N];
struct node{int l,r,ans_gcd,ans_gcd_1,ans_gcd_2,ans_max_1,ans_max_2;};
struct segtree {
    node tree[N*4];
    node merge(node l,node r) {
        node p={};
        p.l=l.l;p.r=r.r;
        p.ans_gcd=gcd(l.ans_gcd,r.ans_gcd);
        if (l.ans_max_1==r.ans_max_1) {
            p.ans_max_1=l.ans_max_1;
            p.ans_gcd_1=gcd(l.ans_gcd_1,r.ans_gcd_1);
            if (l.ans_max_2==r.ans_max_2) {
                p.ans_max_2=l.ans_max_2;
                p.ans_gcd_2=gcd(l.ans_gcd_2,r.ans_gcd_2);
            }
            else if (l.ans_max_2>r.ans_max_2) {
                p.ans_max_2=l.ans_max_2;
                p.ans_gcd_2=gcd(l.ans_gcd_2,r.ans_gcd);
            }
            else {
                p.ans_max_2=r.ans_max_2;
                p.ans_gcd_2=gcd(l.ans_gcd,r.ans_gcd_2);
            }
        }
        else {
            if (l.ans_max_1>r.ans_max_1) {
                p.ans_max_1=l.ans_max_1;
                p.ans_gcd_1=gcd(l.ans_gcd_1,r.ans_gcd);
                if (l.ans_max_2==r.ans_max_1) {
                    p.ans_max_2=l.ans_max_2;
                    p.ans_gcd_2=gcd(l.ans_gcd_2,r.ans_gcd_1);
                }
                else if (l.ans_max_2>r.ans_max_1) {
                    p.ans_max_2=l.ans_max_2;
                    p.ans_gcd_2=gcd(l.ans_gcd_2,r.ans_gcd);
                }
                else {
                    p.ans_max_2=r.ans_max_1;
                    p.ans_gcd_2=gcd(l.ans_gcd,r.ans_gcd_1);
                }
            }
            else {
                p.ans_max_1=r.ans_max_1;
                p.ans_gcd_1=gcd(l.ans_gcd,r.ans_gcd_1);
                if (l.ans_max_1==r.ans_max_2) {
                    p.ans_max_2=l.ans_max_1;
                    p.ans_gcd_2=gcd(l.ans_gcd_1,r.ans_gcd_2);
                }
                else if (l.ans_max_1>r.ans_max_2) {
                    p.ans_max_2=l.ans_max_1;
                    p.ans_gcd_2=gcd(l.ans_gcd_1,r.ans_gcd);
                }
                else {
                    p.ans_max_2=r.ans_max_2;
                    p.ans_gcd_2=gcd(l.ans_gcd,r.ans_gcd_2);
                }
            }
        }
        return p;
    }
    void up(int p) {
        tree[p]=merge(tree[p*2],tree[p*2+1]);
    }
    void build(int p,int l,int r) {
        tree[p].l=l;tree[p].r=r;
        if (l==r) {
            tree[p].ans_gcd_1=0;
            tree[p].ans_gcd_2=a[l];
            tree[p].ans_gcd=tree[p].ans_max_1=a[l];
            tree[p].ans_max_2=0;
            return;
        }
        int mid=(l+r)/2;
        build(p*2,l,mid);
        build(p*2+1,mid+1,r);
        up(p);
    }
    void modify(int p,int pos) {
        if (tree[p].l==tree[p].r) {
            tree[p].ans_gcd_1=0;
            tree[p].ans_gcd_2=a[pos];
            tree[p].ans_gcd=tree[p].ans_max_1=a[pos];
            tree[p].ans_max_2=0;
            return;
        }
        if (pos<=tree[p*2].r)modify(p*2,pos);
        else modify(p*2+1,pos);
        up(p);
    }
    node query(int p,int l,int r) {
        if (l<=tree[p].l&&tree[p].r<=r)return tree[p];
        if (l<=tree[p*2].r&&tree[p*2+1].l<=r)return merge(query(p*2,l,r),query(p*2+1,l,r));
        if (l<=tree[p*2].r)return query(p*2,l,r);
        return query(p*2+1,l,r);
    }
}seg;
int get_ans() {
    node Fi_ans=seg.query(1,1,n);
    // cout<<Fi_ans.ans_max_1<<" "<<Fi_ans.ans_gcd_1<<endl;
    // cout<<Fi_ans.ans_max_2<<" "<<Fi_ans.ans_gcd_2<<endl;
    if (Fi_ans.ans_max_2==0)return Fi_ans.ans_max_1*2;
    return max(Fi_ans.ans_max_1+Fi_ans.ans_gcd_1,Fi_ans.ans_max_2+Fi_ans.ans_gcd_2);
}
inline void solve() {
    cin>>n;
    for (int i=1;i<=n;i++)cin>>a[i];
    seg.build(1,1,n);
    cout<<get_ans()<<endl;
    cin>>q;
    for (int i=1;i<=q;i++) {
        int id,val;
        cin>>id>>val;
        a[id]=val;
        seg.modify(1,id);
        cout<<get_ans()<<endl;
    }
}
/*
2^n-(ans_0_n)
ans_0:0...010...010...010...010...0
ans_0_i=ans_0_i-1+ans_0_i-2
*/
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T=1;
    // cin>>T;
    while (T--){solve();}
    return 0;
}