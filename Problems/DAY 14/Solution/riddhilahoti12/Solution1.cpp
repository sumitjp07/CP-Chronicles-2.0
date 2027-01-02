#include <iostream>
#include <vector>

using namespace std;

// Approach: Use the k-th Catalan number C_k = (2k)! / (k! * k! * (k + 1)) mod (10^9 + 7) where k = n / 2.
// Time Complexity: O(n + log M) for computing factorials and modular inverse.
// Space Complexity: O(n) for storing the factorial array.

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

    int n;
    if (!(cin >> n)) return 0;

    
    if (n % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    int k = n / 2;

   
    vector<long long> fact(n + 1, 1);
    for (int i = 1; i <= n; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }

    
    long long numerator = fact[n];
    long long denominator = (fact[k] * fact[k]) % MOD;
    denominator = (denominator * (k + 1)) % MOD;

    long long ans = (numerator * modInverse(denominator)) % MOD;
    cout << ans << '\n';

    return 0;
}