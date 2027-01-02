// Approach
// Burnside's lemma: the number of necklaces of length n with m colours equals
// (1/n) * sum over divisors d of n of phi(d) * m^(n/d), because a rotation by a
// shift with gcd(i, n) = d leaves m^d colourings fixed and there are phi(n/d)
// such shifts (rewritten here over d | n).
// n and m are at most 1e6, so n is factorised by trial division up to sqrt(n),
// every divisor d is generated from the prime powers, and phi(d) comes from the
// same factorisation. The division by n is done with a modular inverse, which is
// safe because n < 1e9+7.
//
// Time complexity:  O(sqrt(n) + tau(n) * log n)   (tau(n) is the divisor count)
// Space complexity: O(tau(n)) for the divisor list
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

    long long n, m;
    if (!(cin >> n >> m)) return 0;

    // Factorise n.
    vector<pair<long long, int>> factors;
    long long rest = n;
    for (long long p = 2; p * p <= rest; p++) {
        if (rest % p == 0) {
            int exponent = 0;
            while (rest % p == 0) { rest /= p; exponent++; }
            factors.push_back({p, exponent});
        }
    }
    if (rest > 1) factors.push_back({rest, 1});

    // Every divisor of n with its Euler phi, built by multiplying prime powers.
    vector<pair<long long, long long>> divisors;  // {d, phi(d)}
    divisors.push_back({1, 1});
    for (auto [prime, exponent] : factors) {
        vector<pair<long long, long long>> next;
        long long powerOfPrime = 1;
        for (int e = 0; e <= exponent; e++) {
            long long phiOfPower = (e == 0) ? 1 : powerOfPrime / prime * (prime - 1);
            for (auto [d, phi] : divisors) {
                next.push_back({d * powerOfPrime, phi * phiOfPower});
            }
            powerOfPrime *= prime;
        }
        divisors.swap(next);
    }

    long long sum = 0;
    for (auto [d, phi] : divisors) {
        long long colourings = power(m % MOD, n / d);
        sum = (sum + (phi % MOD) * colourings) % MOD;
    }

    long long answer = sum * power(n % MOD, MOD - 2) % MOD;
    cout << answer << "\n";
    return 0;
}
