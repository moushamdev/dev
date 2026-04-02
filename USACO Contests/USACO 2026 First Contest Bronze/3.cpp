#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 505;
static const int MAXM = 505;

long long a[MAXN * MAXN];
long long sumK[MAXM * MAXM];

inline int idx(int i, int j, int width) {
    return i * width + j;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K, Q;
    cin >> N >> K >> Q;

    int M = N - K + 1;

    const int W_A = N + 1;
    const int W_S = M + 1;

    memset(a, 0, sizeof(a));
    memset(sumK, 0, sizeof(sumK));

    long long current_max = 0;

    while (Q--) {
        int r, c;
        long long v;
        cin >> r >> c >> v;

        int id_a = idx(r, c, W_A);
        long long delta = v - a[id_a];
        a[id_a] = v;

        int i_start = max(1, r - K + 1);
        int i_end   = min(M, r);
        int j_start = max(1, c - K + 1);
        int j_end   = min(M, c);

        for (int i = i_start; i <= i_end; i++) {
            int base = i * W_S;
            for (int j = j_start; j <= j_end; j++) {
                long long &cell = sumK[base + j];
                cell += delta;
                if (cell > current_max)
                    current_max = cell;
            }
        }

        cout << current_max << '\n';
    }

    return 0;
}
