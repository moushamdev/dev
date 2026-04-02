// Problem Link: https://captnemo.in/codechef/problems/easy/SNSOCIAL.html

/*
APPROACH OF MULTI-SOURCE BFS ON THE PROBLEM:
    1. The highest value of cell present is the source as that is what all cells will achieve at the end, so we consider that to be the source and then perform multisource bfs considering all such cells as source
    2. Mark all the source cells' dist to be 0
    3. Then we for all 8 directional neighbors of source we mark their dist to be dist of source + 1 and so on continue marking all dist unless queue empty, and simultaneously we also keep making sure ans has the max dist value
*/

#include <bits/stdc++.h>
using namespace std;

constexpr int dirns(8);
constexpr pair<int, int> change[dirns]{{-1, -1}, {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}};

int multiSourceBFS(const vector<vector<int>> &grid, int n, int m)
{
    int maxValue = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            maxValue = max(maxValue, grid[i][j]);

    queue<pair<int, int>> q;                         // i, j (row, column)
    vector<vector<int>> dist(n, vector<int>(m, -1)); // n * m, Unvisited => -1, not 0 as

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (grid[i][j] == maxValue)
            {
                q.emplace(i, j);
                dist[i][j] = 0; // the sources are at dist 0, its 8 directional neighbors in dist 1, and so on, dist increases which signifies the hours
            }

    int ans = 0;

    // Standard BFS
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();

        for (int d = 0; d < dirns; d++)
        {
            int new_x = x + change[d].first, new_y = y + change[d].second;
            if (new_x >= 0 && new_y >= 0 && new_x < n && new_y < m)
                if (dist[new_x][new_y] == -1)
                {
                    dist[new_x][new_y] = dist[x][y] + 1;
                    ans = max(ans, dist[new_x][new_y]); // whatever new dist we update, ans also gets updates accordingly so ans has the max possible dist value
                    q.emplace(new_x, new_y);
                }
        }
    }

    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        int n, m;
        cin >> n >> m;

        vector<vector<int>> grid(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                cin >> grid[i][j];

        cout << multiSourceBFS(grid, n, m) << '\n';
    }
}
