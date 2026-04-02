// Problem Link: https://leetcode.com/problems/number-of-islands/description/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    static constexpr int adj{4};
    static constexpr pair<int, int> arr[]{{0, -1}, {-1, 0}, {1, 0}, {0, 1}};

public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n));
        int islands = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (visited[i][j] || grid[i][j] == '0')
                    continue;
                stack<pair<int, int>> st;
                st.emplace(i, j);
                visited[i][j] = true;

                while (!st.empty()) {
                    auto [r, c] = st.top();
                    st.pop();

                    for (int k = 0; k < adj; k++) {
                        int row = r + arr[k].first, col = c + arr[k].second;
                        if (row >= 0 && row < m && col >= 0 && col < n &&
                            !visited[row][col] && grid[row][col] == '1') {
                            visited[row][col] = true;
                            st.emplace(row, col);
                        }
                    }
                }

                islands++;
            }
        }

        return islands;
    }
};