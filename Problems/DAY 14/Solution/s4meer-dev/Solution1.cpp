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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    if (!(cin >> n)) {
        return 0;
    }

    if (n % 2 != 0) {
        cout << 0 << '\n';
        return 0;
    }

    long long k = n / 2;
    long long factN = 1;
    long long factK = 1;
    long long factK1 = 1;

    for (long long i = 1; i <= n; ++i) {
        factN = (factN * i) % MOD;
        if (i == k) {
            factK = factN;
        }
        if (i == k + 1) {
            factK1 = factN;
        }
    }

    long long denom = (factK * factK1) % MOD;
    long long ans = (factN * modPow(denom, MOD - 2)) % MOD;
    cout << ans << '\n';
    return 0;
}
