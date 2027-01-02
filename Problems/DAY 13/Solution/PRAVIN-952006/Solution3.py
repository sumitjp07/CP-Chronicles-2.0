# Approach:
# So basically we have n dishes (up to 18) and we need to pick m of them in some order to
# maximize total satisfaction, where eating dish y right after dish x gives an extra bonus c.
# Since n is small, we can use bitmask DP where dp[last][mask] stores the max satisfaction
# after eating the dishes in mask and ending with dish last.
# Precompute gain[last][nxt] = a[nxt] + bonus[last][nxt] so the inner loop does fewer lookups.
# Start with dp[i][1 << i] = a[i], then for every mask with fewer than m bits, try every
# uneaten dish nxt and update dp[nxt][mask | (1 << nxt)].
# Final answer is the max value over all masks that have exactly m bits set.
# Time Complexity: O(n^2 * 2^n)
# Space Complexity: O(n * 2^n)

import sys

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    it = iter(data)
    n = int(next(it))
    m = int(next(it))
    k = int(next(it))
    a = [int(next(it)) for _ in range(n)]
    gain = [[a[j] for j in range(n)] for _ in range(n)]
    for _ in range(k):
        x = int(next(it)) - 1
        y = int(next(it)) - 1
        c = int(next(it))
        gain[x][y] += c

    if m == 1:
        print(max(a))
        return

    lim = 1 << n
    bits = [1 << i for i in range(n)]
    dp = [[-1] * lim for _ in range(n)]
    for i in range(n):
        dp[i][bits[i]] = a[i]

    ans = 0
    for mask in range(1, lim):
        cnt = mask.bit_count()
        if cnt > m:
            continue
        if cnt == m:
            for last in range(n):
                if mask & bits[last]:
                    v = dp[last][mask]
                    if v > ans:
                        ans = v
            continue

        present = [i for i in range(n) if mask & bits[i]]
        absent = [i for i in range(n) if not (mask & bits[i])]
        for last in present:
            cur = dp[last][mask]
            if cur < 0:
                continue
            grow = gain[last]
            for nxt in absent:
                nmask = mask | bits[nxt]
                cand = cur + grow[nxt]
                drow = dp[nxt]
                if cand > drow[nmask]:
                    drow[nmask] = cand

    print(ans)

if __name__ == "__main__":
    solve()
