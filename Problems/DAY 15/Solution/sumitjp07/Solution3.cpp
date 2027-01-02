// Problem: CSES 1733 - Finding Periods
// Link: https://cses.fi/problemset/task/1733
//
// Approach:
// A length p (1 <= p <= n) is a period of string s if and only if
// s[0..n-p-1] == s[p..n-1], meaning that (n - p) is either 0 or a proper
// border length of s.
// Compute the KMP prefix function (pi) of s. Walking len = pi[n - 1],
// pi[len - 1], ... visits all proper borders in strictly decreasing order, so
// (n - len) directly yields all periods in strictly increasing order. Finally,
// append n itself since the full length is always a period.
//
// Time Complexity: O(n), where n = |s|
// Space Complexity: O(n)

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) {
        return 0;
    }

    int n = static_cast<int>(s.size());
    vector<int> pi(n, 0);
    for (int i = 1, j = 0; i < n; ++i) {
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) {
            pi[i] = ++j;
        }
    }

    bool first = true;
    for (int len = pi[n - 1]; len > 0; len = pi[len - 1]) {
        if (!first) {
            cout << ' ';
        }
        cout << (n - len);
        first = false;
    }
    if (!first) {
        cout << ' ';
    }
    cout << n << '\n';
    return 0;
}
