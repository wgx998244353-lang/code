::cute-table{tuack}

| 情况 | 总求值 | 在线求值 | 离线求值 |
| :---: | :---: | :---: | :---: |
| $[l,r] \rightarrow [l-1,r]$ | $f(l-1,r)-f(l-1,l-1)$ | $-f(l-1,l-1)$ | $f(l-1,r)$ |
| $[l-1,r] \rightarrow [l,r]$ | $-(f(l-1,r)-f(l-1,l-1))$ | $f(l-1,l-1)$ | $-f(l-1,r)$ |
| $[l,r] \rightarrow [l,r+1]$ | $f(r+1,r)-f(r+1,l-1)$ | $f(r+1,r)$ | $-f(r+1,l-1)$ |
| $[l,r+1] \rightarrow [l,r]$ | $-(f(r+1,r)-f(r+1,l-1))$ | $-f(r+1,r)$ | $f(r+1,l-1)$ |