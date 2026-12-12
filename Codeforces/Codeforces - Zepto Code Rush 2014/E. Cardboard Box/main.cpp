#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define pii pair<int,int>
using namespace std;
constexpr int N = 3e6 + 5;
int n, m, a[N], b_1[N], c[N], sum[N];
bool vis[N * 2];
priority_queue<pii, vector<pii >, greater<> > pq_1, pq_2;

void clear(priority_queue<pii, vector<pii >, greater<> > &pq) {
    while (!pq.empty() && vis[pq.top().second]) { pq.pop(); }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b_1[i];
        c[i] = b_1[i] - a[i];
    }
    for (int i = 1; i <= n; i++) {
        pq_1.emplace(a[i], i);
        pq_2.emplace(b_1[i], i);
    }
    int ans = 0;
    for (int i = 1; i <= m; i++) {
        clear(pq_1);
        clear(pq_2);
        int id = pq_1.top().second;
        int x_id = pq_1.top().second, x_ans = pq_1.top().first;
        pq_1.pop();
        clear(pq_1);
        if (!pq_1.empty() && i != m) {
            int y_id = pq_1.top().second, y_ans = pq_1.top().first;
            if (!pq_2.empty() && pq_2.top().first <= x_ans + y_ans) {
                id = pq_2.top().second;
                pq_1.emplace(x_ans, x_id);
                pq_2.pop();
            }
        }
        if (id <= n) { pq_1.emplace(c[id], id + n); }
        if (id <= n) {
            ans += a[id];
            sum[id]++;
        } else {
            ans += c[id - n];
            sum[id - n]++;
        }
        vis[id] = true;
    }
    cout << ans << endl;
    for (int i = 1; i <= n; i++) { cout << sum[i]; }
    cout << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T = 1;
    // cin>>T;
    while (T--)solve();
    return 0;
}
