#include<bits/stdc++.h>
#define pii pair<int,int>
#define endl '\n'
using namespace std;
int query(int l,int r);
std::pair<int,int> solve(int k) {
    for (int i=1;i<k;i++) {
        for (int l=1,d=0;l+(1<<i)-1<=(1<<k);l+=(1<<i),d^=1) {
            int r=l+(1<<i)-1;
            if (!d) {
                if (l==1) {
                    if (query(l,r+1)) {
                        if (query(l,r))return {l,r};
                        return {r+1,r+1};
                    }
                }
            }
            else {
                if (r==(1<<k)) {
                    if (query(l-1,r)) {
                        if (query(l,r))return {l,r};
                        return {l-1,l-1};
                    }
                }
                else {
                    if (query(l-1,r+(1<<i)+1)) {
                        if (query(l,r))return {l,r};
                        else if (query(l-1,l-1))return {l-1,l-1};
                        else if (query(r+1,r+(1<<i)))return {r+1,r+(1<<i)};
                        return {r+(1<<i)+1,r+(1<<i)+1};
                    }
                }
            }
        }
    }
    if (query(1,1))return {1,1};
    else if (query(1<<k,1<<k))return {1<<k,1<<k};
    return {1,1<<k};
}