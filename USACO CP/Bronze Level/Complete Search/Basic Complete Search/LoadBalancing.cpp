// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=617

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("balancing.in", "r", stdin);
    freopen("balancing.out", "w", stdout);

    int N, B;
    cin >> N >> B;

    vector<pair<int, int>> pos(N);
    for (int i = 0; i < N; i++)
        cin >> pos[i].first >> pos[i].second;

    int ans = INT_MAX;
    for (int i = 0; i < N; i++)
    {
        int x_line = pos[i].first + 1;

        for (int j = 0; j < N; j++)
        {
            int y_line = pos[j].second + 1;

            int first_quad = 0, second_quad = 0, third_quad = 0, fourth_quad = 0;
            for (int c = 0; c < N; c++)
                if (pos[c].first < x_line)
                    if (pos[c].second < y_line)
                        third_quad++;
                    else
                        second_quad++;
                else
                    if (pos[c].second < y_line)
                        fourth_quad++;
                    else
                        first_quad++;

            ans = min(ans, max({first_quad, second_quad, third_quad, fourth_quad}));
        }
    }

    cout << ans << '\n';
    return 0;
}
