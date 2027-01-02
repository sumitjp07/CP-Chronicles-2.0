// Problem: CSES 2064 - Bracket Sequences I
// Link: https://cses.fi/problemset/task/2064
//
// Approach:
// A valid bracket sequence of length n needs an equal number of '(' and ')'.
// If n is odd, no valid sequence exists so the answer is 0.
// If n is even, let k = n / 2. The count of valid sequences is the k-th Catalan number:
//   C(k) = C(2k, k) / (k + 1) mod (10^9 + 7).
// We precompute factorials up to n, then compute modular inverses using
// Fermat's Little Theorem (a^(MOD-2) mod MOD).
//
// Time Complexity: O(n)
// Space Complexity: O(n)

#include <iostream>
#include <vector>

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

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    if (n % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    int k = n / 2;
    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    long long denom = (fact[k] * fact[k]) % MOD;
    denom = (denom * (k + 1)) % MOD;

    long long ans = (fact[n] * modPow(denom, MOD - 2)) % MOD;
    cout << ans << '\n';
    return 0;
}
