// Problem: CSES 1753 - String Matching
// Link: https://cses.fi/problemset/task/1753
//
// Approach:
// Use the Knuth-Morris-Pratt (KMP) algorithm.
// First, compute the longest proper prefix-suffix (LPS / prefix function) array
// for the pattern p. Then scan through the text s maintaining the length of the
// current matched prefix of p. Whenever the matched length reaches |p|, we found
// an occurrence (including overlapping ones), increment the answer, and fall
// back using lps[j - 1] to continue searching for overlapping matches.
//
// Time Complexity: O(n + m), where n = |s| and m = |p|
// Space Complexity: O(m)

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string text, pattern;
    if (!(cin >> text >> pattern)) {
        return 0;
    }

    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());

    if (m == 0 || m > n) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> lps(m, 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && pattern[i] != pattern[j]) {
            j = lps[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            lps[i] = ++j;
        }
    }

    long long count = 0;
    for (int i = 0, j = 0; i < n; ++i) {
        while (j > 0 && text[i] != pattern[j]) {
            j = lps[j - 1];
        }
        if (text[i] == pattern[j]) {
            ++j;
            if (j == m) {
                ++count;
                j = lps[j - 1];
            }
        }
    }

    cout << count << '\n';
    return 0;
}
