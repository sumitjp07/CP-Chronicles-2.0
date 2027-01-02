#include <iostream>

using namespace std;

const long long MOD = 1000000007LL;

long long modPow(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) {
            res = (res * base) % MOD;
        }
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

long long computeGcd(long long a, long long b) {
    while (b != 0) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    if (!(cin >> n >> m)) {
        return 0;
    }

    long long sum = 0;
    for (long long k = 0; k < n; ++k) {
        sum = (sum + modPow(m, computeGcd(k, n))) % MOD;
    }

    long long ans = (sum * modPow(n, MOD - 2)) % MOD;
    cout << ans << '\n';
    return 0;
}
