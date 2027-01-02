// Approach
// Count the numbers in [1, n] divisible by at least one of the k primes with
// inclusion-exclusion over all 2^k subsets: a subset with an odd number of primes
// contributes +n / product, an even-sized subset subtracts n / product.
// Products are built in 128-bit arithmetic and abandoned as soon as they exceed n,
// so no overflow can occur even though n is up to 1e18.
//
// Time complexity:  O(2^k * k)  (k <= 20, about 2e7 cheap steps)
// Space complexity: O(1) extra beyond the input array
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unsigned long long n;
    int k;
    if (!(cin >> n >> k)) return 0;

    vector<unsigned long long> primes(k);
    for (int i = 0; i < k; i++) cin >> primes[i];

    long long total = 0;
    const int masks = 1 << k;
    for (int mask = 1; mask < masks; mask++) {
        __int128 product = 1;
        bool overflow = false;
        int bits = 0;
        for (int i = 0; i < k; i++) {
            if (mask & (1 << i)) {
                bits++;
                product *= primes[i];
                if (product > (__int128)n) { overflow = true; break; }
            }
        }
        if (overflow) continue;               // product exceeds n: contributes 0
        long long count = (long long)((__int128)n / product);
        if (bits & 1) total += count;
        else total -= count;
    }

    cout << total << "\n";
    return 0;
}
