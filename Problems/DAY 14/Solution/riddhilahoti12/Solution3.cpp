#include <iostream>
#include <numeric>

using namespace std;

// Approach: Apply Burnside's Lemma summing m^gcd(n, k) over all n rotations and dividing by n modulo (10^9 + 7).
// Time Complexity: O(n log n) for computing gcd and binary exponentiation for each of the n rotations.
// Space Complexity: O(1) auxiliary space.

const long long MOD = 1e9 + 7;

long long power(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

long long modInverse(long long x) {
    return power(x, MOD - 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    if (!(cin >> n >> m)) return 0;

    long long ans = 0;

    for (long long k = 0; k < n; k++) {
        ans = (ans + power(m, gcd(n, k))) % MOD;
    }

   
    ans = (ans * modInverse(n)) % MOD;
    cout << ans << '\n';

    return 0;
}