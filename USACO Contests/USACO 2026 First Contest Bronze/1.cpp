#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int64 A, B, cA, cB, fA;
        cin >> A >> B >> cA >> cB >> fA;

        if (A >= fA) {
            cout << 0 << '\n';
            continue;
        }

        int64 lo = 0, hi = (int64)1e18;
        while (lo < hi) {
            int64 x = (lo + hi) / 2;

            int64 y_low = B / cB;
            int64 y_high = (B + x) / cB;

            int64 worst = LLONG_MAX;

            // Case y = y_low
            {
                int64 k = B + x - (y_low + 1) * cB + 1;
                if (k < 0) k = 0;
                if (k <= x) {
                    worst = min(worst, A + k + cA * y_low);
                }
            }

            // Case y = y_high
            {
                worst = min(worst, A + cA * y_high);
            }

            if (worst >= fA) hi = x;
            else lo = x + 1;
        }

        cout << lo << '\n';
    }
    return 0;
}
