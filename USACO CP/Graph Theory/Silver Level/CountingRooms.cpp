// Problem Link: https://cses.fi/problemset/task/1192

#include <bits/stdc++.h>
using namespace std;

constexpr char FLOOR('.');
constexpr short DIRECTIONS(4);
constexpr pair<short, short> MOVEMENTS[DIRECTIONS]{{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

int dfs(int height, int width, const vector<vector<char>> &map)
{
    vector<vector<bool>> vis(height, vector<bool>(width));
    int num_rooms = 0;

    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            if (!vis[i][j] && map[i][j] == FLOOR)
            {
                num_rooms++;
                stack<pair<int, int>> st;
                st.emplace(i, j), vis[i][j] = true;

                while (!st.empty())
                {
                    auto [row, col] = st.top();
                    st.pop();

                    for (int a = 0; a < DIRECTIONS; a++)
                        {
                            int n_row = row + MOVEMENTS[a].first, n_col = col + MOVEMENTS[a].second;
                            if (n_row >= 0 && n_row < height && n_col >= 0 && n_col < width && map[n_row][n_col] == FLOOR && !vis[n_row][n_col])
                                st.emplace(n_row, n_col), vis[n_row][n_col] = true;
                        }
                }
            }

    return num_rooms;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<char>> map(n, vector<char>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> map[i][j];

    cout << dfs(n, m, map) << '\n';
    return 0;
}
