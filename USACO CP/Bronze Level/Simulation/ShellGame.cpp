// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=891

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("shell.in", "r", stdin);
    freopen("shell.out", "w", stdout);

    int N;
    cin >> N;

    vector<tuple<int, int, int>> details(N);
    for (int i = 0; i < N; i++)
        cin >> get<0>(details[i]) >> get<1>(details[i]) >> get<2>(details[i]);

    int count = 0;
    for (int i = 1; i <= 3; i++)
    {
        int ct = 0;
        int pebble = i;
        for (int j = 0; j < N; j++)
        {
            if (get<0>(details[j]) == pebble)
                pebble = get<1>(details[j]);
            else if (get<1>(details[j]) == pebble)
                pebble = get<0>(details[j]);

            if (get<2>(details[j]) == pebble)
                ct++;
        }

        count = max(count, ct);
    }

    cout << count << '\n';
    return 0;
}
