// CSES 1653 - Elevator Rides
//
// n people, elevator capacity x, minimum number of rides.
//
// Bitmask DP. dp[mask] = (rides, weight in the last ride), compared
// lexicographically: fewer rides first, then the lighter last ride, because a
// lighter last ride leaves room for more people later.
//
// Adding person i to a mask: if the last ride still has room, the ride count is
// unchanged and the last ride gets heavier; otherwise a new ride starts with
// that person alone. The empty state is treated as a full last ride so the
// first person opens ride 1.
//
// 2^n states, n <= 20, 20 transitions each.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long x;
    if (!(cin >> n >> x)) return 0;

    vector<long long> w(n);
    for (auto &v : w) cin >> v;

    const int full = (1 << n) - 1;
    const int INF = n + 1;

    vector<int> rides(1 << n, INF);
    vector<long long> last(1 << n, x);

    rides[0] = 0;
    last[0] = x;  // empty elevator: the first person opens a new ride

    for (int mask = 0; mask <= full; ++mask) {
        if (rides[mask] > n) continue;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) continue;
            int nxt = mask | (1 << i);
            int nr;
            long long nl;
            if (last[mask] + w[i] <= x) {
                nr = rides[mask];
                nl = last[mask] + w[i];
            } else {
                nr = rides[mask] + 1;
                nl = w[i];
            }
            if (nr < rides[nxt] || (nr == rides[nxt] && nl < last[nxt])) {
                rides[nxt] = nr;
                last[nxt] = nl;
            }
        }
    }

    cout << rides[full] << '\n';
    return 0;
}
