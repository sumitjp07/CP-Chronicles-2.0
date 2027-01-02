// Problem: CSES 2185 - Prime Multiples
// Link: https://cses.fi/problemset/task/2185
//
// Approach:
// We want to count integers in [1, n] divisible by at least one of k given distinct primes.
// Adding n / p for each prime double-counts numbers divisible by multiple primes.
// Using Inclusion-Exclusion via DFS over non-empty subsets of primes:
//   - For odd-sized subsets, add n / product.
//   - For even-sized subsets, subtract n / product.
// Before multiplying product by the next prime, we check (prod > n / p) to avoid
// 64-bit integer overflow and prune branches where product already exceeds n.
//
// Time Complexity: O(2^k) in the worst case (much faster in practice due to pruning)
// Space Complexity: O(k)

#include <iostream>
#include <vector>

using namespace std;

long long n;
int k;
vector<long long> primes;
long long answer = 0;

void dfs(int idx, long long prod, int count) {
    for (int i = idx; i < k; i++) {
        if (prod > n / primes[i]) {
            continue;
        }
        long long nextProd = prod * primes[i];
        int nextCount = count + 1;
        if (nextCount % 2 == 1) {
            answer += n / nextProd;
        } else {
            answer -= n / nextProd;
        }
        dfs(i + 1, nextProd, nextCount);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> k)) {
        return 0;
    }

    primes.resize(k);
    for (int i = 0; i < k; i++) {
        cin >> primes[i];
    }

    dfs(0, 1, 0);
    cout << answer << '\n';
    return 0;
}
