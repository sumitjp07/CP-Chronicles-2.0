// Approach: Bitmask DP over subsets of chosen dishes and the last eaten dish.
// Let `dp[mask * n + last]` be the maximum satisfaction when eating subset `mask`
// ending at `last`. Base states have one dish (`1 << i`). We advance states
// with fewer than `m` dishes by picking an unused dish `nxt` and adding
// `a[nxt] + bonus[last][nxt]`. Answer is max over all `mask` with `m` set bits.
//
// Time Complexity: O(n^2 * 2^n)
// Space Complexity: O(n * 2^n)

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    if (!(cin >> n >> m >> k)) {
        return 0;
    }

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<long long> bonus(n * n, 0);
    for (int i = 0; i < k; ++i) {
        int x, y;
        long long c;
        cin >> x >> y >> c;
        bonus[(x - 1) * n + (y - 1)] = c;
    }

    int totalMasks = 1 << n;
    vector<long long> dp(static_cast<size_t>(totalMasks) * n, -1);
    for (int i = 0; i < n; ++i) {
        dp[static_cast<size_t>(1 << i) * n + i] = a[i];
    }

    long long ans = 0;
    for (int mask = 1; mask < totalMasks; ++mask) {
        int eaten = __builtin_popcount(static_cast<unsigned int>(mask));
        if (eaten > m) {
            continue;
        }
        size_t base = static_cast<size_t>(mask) * n;
        for (int last = 0; last < n; ++last) {
            long long cur = dp[base + last];
            if (cur < 0) {
                continue;
            }
            if (eaten == m) {
                ans = max(ans, cur);
                continue;
            }
            for (int nxt = 0; nxt < n; ++nxt) {
                if (mask & (1 << nxt)) {
                    continue;
                }
                size_t nextIdx = static_cast<size_t>(mask | (1 << nxt)) * n + nxt;
                long long val = cur + a[nxt] + bonus[last * n + nxt];
                if (val > dp[nextIdx]) {
                    dp[nextIdx] = val;
                }
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
