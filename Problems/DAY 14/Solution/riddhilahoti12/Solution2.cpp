#include <iostream>
#include <vector>

using namespace std;

// Approach: Use the Principle of Inclusion-Exclusion over all non-empty subsets of primes, avoiding overflow by checking if product exceeds n.
// Time Complexity: O(2^k * k) for iterating through all 2^k - 1 subsets of size up to k.
// Space Complexity: O(k) for storing the prime numbers.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    int k;
    if (!(cin >> n >> k)) return 0;

    vector<long long> a(k);
    for (int i = 0; i < k; i++) {
        cin >> a[i];
    }

    long long ans = 0;

    
    for (int mask = 1; mask < (1 << k); mask++) {
        long long prod = 1;
        int bits = 0;
        bool overflow = false;

        for (int i = 0; i < k; i++) {
            if (mask & (1 << i)) {
                bits++;
                
                if (prod > n / a[i]) {
                    overflow = true;
                    break;
                }
                prod *= a[i];
            }
        }

        if (overflow) continue;

        
        if (bits % 2 == 1) {
            ans += n / prod;
        } else {
            ans -= n / prod;
        }
    }

    cout << ans << '\n';

    return 0;
}