// ProblemLink: https://leetcode.com/problems/flood-fill/description/

#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    static constexpr int adj{4}; // IMP: NON STATIC DATA MEMBER CAN'T BE COMPILE TIME CONSTANT EXPRESSION
    static constexpr pair<int, int> arr[]{{0, -1}, {-1, 0}, {1, 0}, {0, 1}};

public:
    vector<vector<int>> floodFill(vector<vector<int>> &image, int sr, int sc,
                                  int color)
    {
        int n = image.size();
        int m = image[0].size();

        vector<vector<bool>> visited(n, vector<bool>(m));
        stack<pair<int, int>> st;
        st.emplace(sr, sc);
        visited[sr][sc] = true;
        int curr_color = image[sr][sc];
        image[sr][sc] = color;

        while (!st.empty())
        {
            auto [r, c] = st.top();
            st.pop();

            for (int i = 0; i < adj; i++)
            {
                int row = r + arr[i].first, col = c + arr[i].second;
                if (row >= 0 && row < n && col >= 0 && col < m &&
                    !visited[row][col] && image[row][col] == curr_color)
                {
                    visited[row][col] = true;
                    st.emplace(row, col);
                    image[row][col] = color;
                }
            }
        }

        return image;
    }
};
