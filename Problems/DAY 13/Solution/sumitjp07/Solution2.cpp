// Approach: Bitmask DP tracking {minimum rides, current ride weight}.
// For every subset `mask` of people, `dp[mask]` stores the lexicographically
// smallest pair (rides, last_ride_weight) achievable so far. Adding an unused
// person `i` either fits into the current ride (`weight + w[i] <= x`) or starts
// a new ride `(rides + 1, w[i])`.
//
// Time Complexity: O(n * 2^n)
// Space Complexity: O(2^n)

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    if (!(cin >> n >> x)) {
        return 0;
    }

    vector<long long> w(n);
    for (int i = 0; i < n; ++i) {
        cin >> w[i];
    }

    int totalMasks = 1 << n;
    vector<pair<int, long long>> dp(totalMasks, {n + 1, 0});
    dp[0] = {1, 0};

    for (int mask = 0; mask < totalMasks; ++mask) {
        auto [rides, curWeight] = dp[mask];
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                continue;
            }
            int nextMask = mask | (1 << i);
            pair<int, long long> candidate =
                (curWeight + w[i] <= x)
                    ? make_pair(rides, curWeight + w[i])
                    : make_pair(rides + 1, w[i]);
            dp[nextMask] = min(dp[nextMask], candidate);
        }
    }

    cout << dp[totalMasks - 1].first << '\n';
    return 0;
}
