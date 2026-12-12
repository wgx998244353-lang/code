#include <bits/stdc++.h>
using namespace std;
#define fi first
#define se second
#define fz(i,a,b) for(int i=a;i<=b;i++)
#define fd(i,a,b) for(int i=a;i>=b;i--)
#define ffe(it,v) for(__typeof(v.begin()) it=v.begin();it!=v.end();it++)
#define fill0(a) memset(a,0,sizeof(a))
#define fill1(a) memset(a,-1,sizeof(a))
#define fillbig(a) memset(a,63,sizeof(a))
#define pb push_back
#define mp make_pair
typedef pair<int, int> pii;
typedef long long ll;
const int MAXN = 3e5 + 5;
int n, m, a[MAXN << 1], vis[MAXN << 1], star[MAXN];
priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > o, t;

void clear(priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > &q) {
    while (!q.empty() && vis[q.top().se]) q.pop();
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++) scanf("%d%d", &a[i], &a[i + n]), a[i + n] -= a[i];
    for (int i = 1; i <= n; i++) o.push(mp(a[i], i)), t.push(mp(a[i] + a[i + n], i));
    ll ans = 0;
    while (m--) {
        clear(o);
        clear(t);
        int i = o.top().se;
        o.pop();
        clear(o);
        if (m && t.size() && a[i] + o.top().fi >= t.top().fi)
            o.push(mp(a[i], i)), i = t.top().se, t.pop();
        if (i <= n) o.push(mp(a[i + n], i + n));
        ans += a[i];
        star[(i > n) ? (i - n) : i]++;
        vis[i] = true;
    }
    printf("%lld\n", ans);
    for (int i = 1; i <= n; i++) printf("%d", star[i]);
    return 0;
}
