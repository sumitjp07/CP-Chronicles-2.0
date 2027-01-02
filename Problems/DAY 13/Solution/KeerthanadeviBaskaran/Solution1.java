
import java.util.Arrays;

class Solution {
    private int[] dp;
    private int n;

    public int countArrangement(int n) {
        this.n = n;
        dp = new int[1 << n];
        Arrays.fill(dp, -1);

        return solve(0);
    }

    private int solve(int mask) {
        if (mask == (1 << n) - 1) {
            return 1;
        }

        if (dp[mask] != -1) {
            return dp[mask];
        }

        int position = Integer.bitCount(mask) + 1;
        int count = 0;

        for (int num = 1; num <= n; num++) {
            int bit = 1 << (num - 1);

            if ((mask & bit) != 0) {
                continue;
            }

            if (num % position == 0 || position % num == 0) {
                count += solve(mask | bit);
            }
        }

        return dp[mask] = count;
    }
}

/*
Approach:
Use Bitmask Dynamic Programming.
Each bit represents whether a number has already been used.
At every position, try unused numbers satisfying the divisibility
condition. Memoize each mask to avoid repeated calculations.

Time Complexity: O(n * 2^n)
Space Complexity: O(2^n)
*/
