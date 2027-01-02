// Approach: Bottom-up bitmask dynamic programming.
// Track the minimum rides and the weight of the last ride.
// Time Complexity: O(n * 2^n)
// Space Complexity: O(2^n)
#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

int main() {
    int n;
    long long x;
    cin >> n >> x;

    vector<long long> weight(n);
    for (int i = 0; i < n; i++) {
        cin >> weight[i];
    }

    // dp[mask] = {number of rides, weight in last ride}
    vector<pair<int, long long>> dp(1 << n, {n + 1, 0});
    dp[0] = {1, 0};

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                int prev = mask ^ (1 << i);
                auto [rides, lastWeight] = dp[prev];

                if (lastWeight + weight[i] <= x) {
                    lastWeight += weight[i];
                } else {
                    rides++;
                    lastWeight = weight[i];
                }

                dp[mask] = min(dp[mask],
                               make_pair(rides, lastWeight));
            }
        }
    }

    cout << dp[(1 << n) - 1].first << '\n';
    return 0;
}
