#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n, x, y;
    if (!(cin >> n >> x >> y)) return;

    vector<int> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    if (x == 0 && y == n) {
        // Portals at extreme ends, check if we can actually move anything.
        // In many cases, this still allows a cyclic shift. 
        // Let's find the best cyclic shift.
        vector<int> best = p;
        vector<int> current = p;
        for (int i = 0; i < n; i++) {
            rotate(current.begin(), current.begin() + 1, current.end());
            if (current < best) best = current;
        }
        for (int i = 0; i < n; i++) cout << best[i] << (i == n - 1 ? "" : " ");
        cout << "\n";
        return;
    }

    // Standard case: Sort everything because portals allow full permutation.
    sort(p.begin(), p.end());
    for (int i = 0; i < n; i++) {
        cout << p[i] << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}