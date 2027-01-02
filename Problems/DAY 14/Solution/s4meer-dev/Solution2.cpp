#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

long long n;
int k;
vector<long long> primes;
__int128 totalCount = 0;

void dfs(int idx, long long prod, int sign) {
    for (int i = idx; i < k; ++i) {
        if (prod > n / primes[i]) {
            break;
        }
        long long nextProd = prod * primes[i];
        totalCount += static_cast<__int128>(sign) * (n / nextProd);
        dfs(i + 1, nextProd, -sign);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n >> k)) {
        return 0;
    }

    primes.resize(k);
    for (int i = 0; i < k; ++i) {
        cin >> primes[i];
    }

    sort(primes.begin(), primes.end());
    dfs(0, 1, 1);

    cout << static_cast<long long>(totalCount) << '\n';
    return 0;
}
