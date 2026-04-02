// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=939

#include <bits/stdc++.h>
using namespace std;

constexpr int SIDE(10);

char grid[SIDE * SIDE];

int id(int x, int y, int C = SIDE) { return x * SIDE + y; }

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("buckets.in", "r", stdin);
    freopen("buckets.out", "w", stdout);

    pair<int, int> B, R, L;

    for (int i = 0; i < SIDE; i++)
        for (int j = 0; j < SIDE; j++)
        {
            int ind = id(i, j);
            char val;
            cin >> val;
            grid[ind] = val;
            if (grid[ind] == '.')
                continue;
            else if (grid[ind] == 'B')
                B = {i, j};
            else if (grid[ind] == 'R')
                R = {i, j};
            else
                L = {i, j};
        }

    int dist = abs(B.first - L.first) + abs(B.second - L.second) - 1;

    // Check if Barn, Lake, and Rock are in the same ROW
    if (B.first == L.first && B.first == R.first)
        if ((R.second > B.second && R.second < L.second) ||
            (R.second < B.second && R.second > L.second))
            dist += 2;

    // Check if Barn, Lake, and Rock are in the same COLUMN
    if (B.second == L.second && B.second == R.second)
        if ((R.first > B.first && R.first < L.first) ||
            (R.first < B.first && R.first > L.first))
            dist += 2;

    cout << dist << endl;
    return 0;
}
