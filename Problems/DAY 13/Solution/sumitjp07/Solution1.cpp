// Approach: Bottom-up Bitmask DP over used numbers `1..n`.
// For a bitmask `mask` of placed numbers, the next 1-indexed position to fill
// is `pos = __builtin_popcount(mask) + 1`. We transition to every unused number
// `num` satisfying `num % pos == 0 || pos % num == 0`.
//
// Time Complexity: O(n * 2^n)
// Space Complexity: O(2^n)

#include <vector>
using namespace std;

class Solution {
public:
    int countArrangement(int n) {
        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, 0);
        dp[0] = 1;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == 0) {
                continue;
            }
            int pos = __builtin_popcount(static_cast<unsigned int>(mask)) + 1;
            for (int num = 1; num <= n; ++num) {
                int bit = 1 << (num - 1);
                if (mask & bit) {
                    continue;
                }
                if (num % pos == 0 || pos % num == 0) {
                    dp[mask | bit] += dp[mask];
                }
            }
        }

        return dp[totalMasks - 1];
    }
};
