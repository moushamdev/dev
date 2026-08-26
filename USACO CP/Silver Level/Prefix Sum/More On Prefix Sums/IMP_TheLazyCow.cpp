// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=416

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("lazy.in", "r", stdin);
    freopen("lazy.out", "w", stdout);

    int N, K;
    cin >> N >> K;

    vector<vector<int>> field(N, vector<int>(N));
    for (auto &row : field)
        for (int &cell : row)
            cin >> cell;

    /*
IDEA: O(N^2)

    MAIN IDEA: For every cell we transform it as,
                X = r + c
                Y = r - c

    dx = r - r0
    dy = c - c0
    |dx| + |dy| <= K

    X - X0 = (r + c) - (r0 + c0)
    Y - Y0 = (r - c) - (c - c0)
    i.e. X - X0 = dx + dy
         Y - Y0 = dx - dy

    |dx| + |dy| = |dx + dy| when dx, dy are same signs and |dx - dy| when they are opposite signs
    i.e. |dx| + |dy| = max(|dx + dy|, |dx - dy|)
    i.e. |dx| + |dy| = max(|X - X0|, |Y - Y0|)
    i.e. max(|X - X0)|, |Y - Y0|) <= K
    i.e. both,
         |X - X0| <= K
    and, |Y - Y0| <= K
    i.e. X0 - K <= X <= X0 + K
    and, Y0 - K <= Y <= Y0 + K

                 Y0+K
               |
      +----------------+
      |                |
      |                |
X0-K  |       ●        |  X0+K
      |     (X0,Y0)    |
      |                |
      +----------------+
               |
             Y0-K

    i.e. after transformation,
         the set of cells is represented by,
            [X0 - K, X0 + K] × [Y0 - K, Y0 + K]



TRANSFORMATION:

    X = r + c
    Y = r - c + N (to avoid negative indices, this doesn't change any distance (its just an indexing trick) because (Y1 + N) - (Y2 + N) = Y1 - Y2)


EMPTY POSITIONS:

    X = r + c
    Y = r - c
    i.e. X + Y = 2r
    Therefore some cells in transformed grid will be impossible in real grid (example, X = 2N, Y = 0)
    But that's fine, we put 0 there



PASSES:

    1. Make the transfomed grid

    2. Make the prefix sum grid,
        P[X][Y] = sum of everything in transformed grid from (1, 1) to (X, Y) both inclusive

    3. Then for original ans, we can't iterate overtransformed grid obv (its jst to help us, not original)
       i.e. for ever original (r, c):
                calculate X, Y
                calculuate square [X - K, X + K] × [Y - K, Y + K]
                get its sum using prefix sum
                ans = max(ans, sum)

    NOTE: rectangle = P[x2][y2] - P[x1-1][y2] - P[x2][y1-1] + P[x1-1][y1-1]
    */

    vector<vector<int>> transformed_grid((N << 1), vector<int>(N << 1)); // IMP: 2N by 2N needed so that 2N + 1 by 2N + 1 prefix array has access
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            transformed_grid[r + c][r - c + N] = field[r][c];

    vector<vector<int>> prefix(((N << 1) + 1), vector<int>((N << 1) + 1)); // IMP: Need the + 1 i.e. 2N + 1 as in int sq = prefix[x2 + 1].... we index + 1 i.e. it may index 2N so we need it to exist (even if value is 0)
    for (int x = 1, end = (N << 1); x <= end; x++)
        for (int y = 1; y <= end; y++)
            prefix[x][y] = prefix[x - 1][y] + prefix[x][y - 1] - prefix[x - 1][y - 1] + transformed_grid[x - 1][y - 1];

    int ans = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
        {
            int X = r + c; // [0, 2N - 2]
            int Y = r - c + N; // [N, 2N - 1]

            int x1 = max(0, X - K); // IMP: X - K can be negative so we take max as the indexing as prefix[0][0] is 0 and thus gives value 0 for all non exisitng in real field to be 0
            int y1 = max(0, Y - K);
            int x2 = min((N << 1) - 2, X + K);
            int y2 = min((N << 1) - 1, Y + K);

            int sq = prefix[x2 + 1][y2 + 1] - prefix[x1][y2 + 1] - prefix[x2 + 1][y1] + prefix[x1][y1]; // Here not [xi - 1] as here the basis is [xi + 1] as the prefix array is 1-indexed but r and x thus X, Y and thus xi are 0-indexed, so we need + 1 i.e. xi + 1 and xi
            ans = max(ans, sq);
        }

    cout << ans;
    return 0;
}
