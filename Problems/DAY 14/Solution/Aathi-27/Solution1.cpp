// Approach
// A valid bracket sequence must have even length n. For a fixed n, the number of
// valid sequences is the Catalan number C(n/2) = C(n, n/2) / (n/2 + 1), because
// every balanced sequence of n brackets is a Dyck path with n/2 up-steps.
// The binomial is evaluated with factorials modulo 1e9+7 and one modular inverse.
//
// Time complexity:  O(n)  (one pass to build factorials, one modular power)
// Space complexity: O(n)  (factorial and inverse-factorial arrays of size n+1)
#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

long long power(long long base, long long exp) {
    long long result = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    // An odd number of brackets can never balance out.
    if (n % 2 == 1) {
        cout << 0 << "\n";
        return 0;
    }

    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;

    // Catalan(n/2) = n! / ((n/2)! * (n/2 + 1)!)
    int half = n / 2;
    long long numerator = fact[n];
    long long denominator = fact[half] * fact[half + 1] % MOD;

    long long answer = numerator * power(denominator, MOD - 2) % MOD;
    cout << answer << "\n";
    return 0;
}
