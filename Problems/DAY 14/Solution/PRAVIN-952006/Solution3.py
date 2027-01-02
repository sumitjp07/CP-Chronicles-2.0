# Approach:
# So basically we want the number of distinct necklaces of n pearls using m colors, where
# two necklaces that match after rotation count as the same. By Burnside's Lemma, for each
# rotation by i steps (0 to n-1), the pearls split into gcd(n, i) cycles and every pearl in
# a cycle must have the same color, giving m^gcd(n, i) unchanged colorings.
# We sum m^gcd(n, i) mod (10^9 + 7) over all i and divide by n using modular inverse.
# Time Complexity: O(n log n)
# Space Complexity: O(1)

import sys
from math import gcd

MOD = 1000000007

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    m = int(data[1])

    total = 0
    for i in range(n):
        total = (total + pow(m, gcd(n, i), MOD)) % MOD

    print((total * pow(n, MOD - 2, MOD)) % MOD)

if __name__ == "__main__":
    solve()
