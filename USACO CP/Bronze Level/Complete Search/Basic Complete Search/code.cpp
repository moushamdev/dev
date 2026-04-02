#include <bits/stdc++.h>
using namespace std;

int main() {

        freopen("circlecross.in", "r", stdin);
    freopen("circlecross.out", "w", stdout);

    string s;
    cin >> s;

    vector<int> first(26, -1);
    vector<bool> active(26, false);

    int ans = 0;

    for (int i = 0; i < s.size(); i++) {
        int c = s[i] - 'A';

        if (!active[c]) {
            active[c] = true;
            first[c] = i;
        } else {
            // second occurrence
            for (int x = 0; x < 26; x++) {
                if (active[x] && first[x] > first[c]) {
                    ans++;
                }
            }
            active[c] = false;
        }
    }

    cout << ans << endl;
}