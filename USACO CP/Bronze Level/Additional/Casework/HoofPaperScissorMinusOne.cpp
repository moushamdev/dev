// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1515

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M; // no. of hoof symbols, no. of games played
    cin >> N >> M;

    vector<vector<char>> interactions(N + 1, vector<char>(N + 1)); // 1-indexed
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= i; j++)
        {
            cin >> interactions[i][j];

            if (interactions[i][j] == 'L')
                interactions[j][i] = 'W';
            else if (interactions[i][j] == 'W')
                interactions[j][i] = 'L';
            else
                interactions[j][i] = 'D';
        }

    for (int i = 0; i < M; i++)
    {
        int h1, h2;
        cin >> h1 >> h2;

        vector<int> c_h1, c_h2;
        for (int i = 1; i <= N; i++)
        {
            if (interactions[h1][i] == 'L')
                c_h1.emplace_back(i);
            if (interactions[h2][i] == 'L')
                c_h2.emplace_back(i);
        }

        sort(c_h1.begin(), c_h1.end());

        int count = count_if(c_h2.begin(), c_h2.end(), [&c_h1](int x)
                             { return binary_search(c_h1.begin(), c_h1.end(), x); });

        if (count)
            cout << ((count * (N-count)) << 1) + (count * count) << '\n';
        else
            cout << 0 << '\n';
    }

    return 0;
}
