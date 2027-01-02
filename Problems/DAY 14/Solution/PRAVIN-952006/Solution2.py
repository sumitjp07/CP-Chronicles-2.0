# Approach:
# So basically we have k distinct primes (up to 20) and we want to count how many numbers
# from 1 to n are divisible by at least one of them. If we just add n // p for each prime,
# numbers divisible by two primes get counted twice, so we use inclusion-exclusion.
# Using a simple DFS over subsets of primes, we add n // prod for odd-sized subsets and
# subtract n // prod for even-sized subsets, stopping early whenever prod * a[i] > n.
# Time Complexity: O(2^k)
# Space Complexity: O(k)

import sys

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    k = int(data[1])
    a = [int(v) for v in data[2:2+k]]

    ans = 0
    def dfs(idx, prod, sign):
        nonlocal ans
        for i in range(idx, k):
            nxt = prod * a[i]
            if nxt > n:
                continue
            ans += sign * (n // nxt)
            dfs(i + 1, nxt, -sign)

    dfs(0, 1, 1)
    print(ans)

if __name__ == "__main__":
    solve()
