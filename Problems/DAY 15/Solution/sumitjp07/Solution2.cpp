// Problem: CSES 1732 - Finding Borders
// Link: https://cses.fi/problemset/task/1732
//
// Approach:
// Compute the KMP prefix function (pi) of the string s, where pi[i] is the
// length of the longest proper prefix of s[0..i] that is also a suffix.
// Every border of s is obtained by repeatedly following the prefix-function
// chain starting from len = pi[n - 1]: len, pi[len - 1], ..., while len > 0.
// This yields all borders in strictly decreasing order, so we reverse them
// to print in increasing order.
//
// Time Complexity: O(n), where n = |s|
// Space Complexity: O(n)

#include <algorithm>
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

    vector<int> borders;
    for (int len = pi[n - 1]; len > 0; len = pi[len - 1]) {
        borders.push_back(len);
    }
    reverse(borders.begin(), borders.end());

    for (size_t i = 0; i < borders.size(); ++i) {
        if (i > 0) {
            cout << ' ';
        }
        cout << borders[i];
    }
    cout << '\n';
    return 0;
}
