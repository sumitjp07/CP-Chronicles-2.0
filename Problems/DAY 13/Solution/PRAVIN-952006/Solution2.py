# Approach:
# So basically we have n people (up to 20) and an elevator with max weight x, and we want
# the minimum number of rides to take everyone up. Greedy doesn't always work here because
# pairing weights differently can save a whole ride, and since n is small we can use bitmask DP.
# Here mask represents which people have already gone up, and dp[mask] packs (min_rides, last_weight)
# into a single integer as (rides << 30) | weight so comparisons stay fast in Python.
# Starting from dp[0] = 1 << 30 (1 ride, 0 weight), for each subset we try picking each person i last:
# if weight + w[i] <= x they fit in the same ride, else we start a new ride with rides + 1 and weight = w[i].
# Final answer is dp[(1 << n) - 1] >> 30.
# Time Complexity: O(n * 2^n)
# Space Complexity: O(2^n)

import sys

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    x = int(data[1])
    w = [int(v) for v in data[2:2+n]]

    BASE = 1 << 30
    WMASK = BASE - 1
    lim = 1 << n
    dp = [(n + 1) << 30] * lim
    dp[0] = BASE

    bits = [1 << i for i in range(n)]
    for mask in range(1, lim):
        best = (n + 1) << 30
        m = mask
        while m:
            lsb = m & -m
            i = lsb.bit_length() - 1
            m ^= lsb
            prev = dp[mask ^ lsb]
            wt = prev & WMASK
            wi = w[i]
            if wt + wi <= x:
                cand = prev + wi
            else:
                cand = ((prev >> 30) + 1) << 30 | wi
            if cand < best:
                best = cand
        dp[mask] = best

    print(dp[lim - 1] >> 30)

if __name__ == "__main__":
    solve()
