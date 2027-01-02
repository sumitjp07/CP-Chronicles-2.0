# Approach:
# So basically we need to count valid bracket sequences of length n modulo 10^9 + 7.
# If n is odd it's impossible to match all brackets so the answer is 0 right away.
# When n is even (n = 2k), the number of valid sequences is just the k-th Catalan number:
# (2k)! / (k! * (k + 1)!) mod (10^9 + 7). We compute the factorials in one loop up to n
# and divide using modular inverse via pow(denom, MOD - 2, MOD).
# Time Complexity: O(n)
# Space Complexity: O(1)

import sys

MOD = 1000000007

def solve():
    data = sys.stdin.read().split()
    if not data:
        return
    n = int(data[0])
    if n % 2 == 1:
        print(0)
        return

    k = n // 2
    fact = 1
    fact_k = 1
    fact_k1 = 1
    for i in range(1, n + 1):
        fact = (fact * i) % MOD
        if i == k:
            fact_k = fact
        if i == k + 1:
            fact_k1 = fact

    denom = (fact_k * fact_k1) % MOD
    print((fact * pow(denom, MOD - 2, MOD)) % MOD)

if __name__ == "__main__":
    solve()
