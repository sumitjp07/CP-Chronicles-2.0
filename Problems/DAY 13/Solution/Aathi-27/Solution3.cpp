// Codeforces 580D - Kefa and Dishes
//
// n dishes, dish i gives a[i] satisfaction. k bonus rules: if dish x is eaten
// immediately before dish y, add c. Eat exactly m dishes, maximise satisfaction.
//
// dp[mask][last] = best satisfaction after eating the set `mask`, with `last`
// eaten most recently. Transitions append one unused dish, adding its a[] and
// the bonus for (last -> next) if a rule exists. The answer is the best state
// whose mask has exactly m bits set.
//
// n <= 18, so 2^18 * 18 states, each with up to 18 transitions.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;

    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    vector<vector<long long>> bonus(n, vector<long long>(n, 0));
    for (int i = 0; i < k; ++i) {
        int x, y;
        long long c;
        cin >> x >> y >> c;
        --x;
        --y;
        bonus[x][y] = max(bonus[x][y], c);
    }

    const int full = 1 << n;
    const long long NEG = LLONG_MIN / 4;
    vector<vector<long long>> dp(full, vector<long long>(n, NEG));

    for (int i = 0; i < n; ++i) dp[1 << i][i] = a[i];

    long long best = 0;
    for (int mask = 1; mask < full; ++mask) {
        int eaten = __builtin_popcount(mask);
        for (int last = 0; last < n; ++last) {
            long long cur = dp[mask][last];
            if (cur == NEG) continue;
            if (eaten == m) {
                best = max(best, cur);
                continue;
            }
            if (eaten > m) continue;
            for (int nxt = 0; nxt < n; ++nxt) {
                if (mask & (1 << nxt)) continue;
                long long cand = cur + a[nxt] + bonus[last][nxt];
                int nmask = mask | (1 << nxt);
                if (cand > dp[nmask][nxt]) dp[nmask][nxt] = cand;
            }
        }
    }

    cout << best << '\n';
    return 0;
}
