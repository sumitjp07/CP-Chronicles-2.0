// Problem: CSES 2209 - Counting Necklaces
// Link: https://cses.fi/problemset/task/2209
//
// Approach:
// Two necklaces are considered identical if one can be rotated to match the other.
// By Burnside's Lemma, the number of distinct necklaces equals the average number
// of colorings fixed by each of the n possible rotations:
//   answer = (1 / n) * sum_{i = 0}^{n - 1} m^(gcd(i, n)) mod (10^9 + 7).
// A rotation by i positions splits the n beads into gcd(i, n) cycles, and every
// bead inside a cycle must share the same color, giving m^(gcd(i, n)) fixed colorings.
// Finally, divide by n using its modular inverse mod (10^9 + 7).
//
// Time Complexity: O(n log n)
// Space Complexity: O(1)

#include <iostream>
#include <numeric>

using namespace std;

const long long MOD = 1000000007;

long long modPow(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) {
            result = (result * base) % MOD;
        }
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }

    long long total = 0;
    for (long long i = 0; i < n; i++) {
        long long cycles = gcd(i, n);
        total = (total + modPow(m, cycles)) % MOD;
    }

    long long ans = (total * modPow(n, MOD - 2)) % MOD;
    cout << ans << '\n';
    return 0;
}
