// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=919

#include <bits/stdc++.h>
using namespace std;

#define MAX_COORDINATE 1003
int region[MAX_COORDINATE][MAX_COORDINATE];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("paintbarn.in", "r", stdin);
    freopen("paintbarn.out", "w", stdout);

    int N, K;
    cin >> N >> K;

    while (N--)
    {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        x1++, y1++; // IMP SILLY MISTAKE: (1, 1), (5, 5) means points (1, 1) to (5, 5) not cells so accordingly make sure the coordinates are arranged, draw in copy to udnerstand what is being said in the comment

        /*
        2D Prefix sums work as,
        a cell value contributes only to cells in the bottom right of it [Since, for every cell (x, y), we take prefix sum of recntangle formed by (0, 0) and (x, y)]

        So, adding [x1][y1] gives whole bottom right of [x1][y1]
        but we dont need [x1][y2+1] and [x2+1][y1] so we remove them
        but then we removed [x2+1][y2+1] twice, so we add it once
        */

        region[x1][y1]++;
        region[x1][y2 + 1]--;
        region[x2 + 1][y1]--;
        region[x2 + 1][y2 + 1]++;
    }

    int ct = 0;
    for (int i = 1, end = MAX_COORDINATE - 1; i < end; i++)
        for (int j = 1; j < end; j++)
        {
            region[i][j] += region[i - 1][j] + region[i][j - 1] - region[i - 1][j - 1];
            if (region[i][j] == K)
                ct++;
        }

    cout << ct << '\n';
    return 0;
}
