#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T, k;
    cin >> T >> k;

    while (T--) {
        long long FjString;
        cin >> FjString;
        string S;
        cin >> S;

        int N = FjString;
        int L = 3 * N;

        int cntC = 0, cntO = 0, cntW = 0;
        for (char c : S) {
            if (c == 'C') cntC++;
            else if (c == 'O') cntO++;
            else cntW++;
        }

        if (cntC % 2 != 0 || cntO % 2 != 0 || cntW % 2 != 0) {
            cout << -1 << '\n';
            continue;
        }

        vector<string> blocks(N);
        for (int i = 0; i < N; i++)
            blocks[i] = S.substr(3 * i, 3);

        bool allSame = true;
        for (int i = 1; i < N; i++)
            if (blocks[i] != blocks[0])
                allSame = false;

        if (allSame && N % 2 == 0) {
            cout << 1 << '\n';
            for (int i = 0; i < L; i++)
                cout << 1 << (i + 1 == L ? '\n' : ' ');
            continue;
        }

        auto id = [&](string &b) {
            if (b == "COW") return 0;
            if (b == "OWC") return 1;
            return 2;
        };

        vector<int> cnt(3, 0);
        vector<int> side(N);
        for (int i = 0; i < N; i++) {
            int t = id(blocks[i]);
            side[i] = cnt[t] % 2;
            cnt[t]++;
        }

        cout << 2 << '\n';

        vector<int> op(3 * N);
        for (int i = 0; i < N; i++) {
            int x = side[i] == 0 ? 1 : 2;
            for (int j = 0; j < 3; j++)
                op[3 * i + j] = x;
        }

        for (int i = 0; i < 3 * N; i++)
            cout << op[i] << (i + 1 == 3 * N ? '\n' : ' ');
    }
    return 0;
}