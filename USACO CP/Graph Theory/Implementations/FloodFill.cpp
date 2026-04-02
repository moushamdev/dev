#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_N((int)1e3);

int grid[MAX_N][MAX_N];     // the grid itself
bool visited[MAX_N][MAX_N]; // keeps track of which nodes have been visited
int curr_size = 0;          // reset to 0 each time we start a new component

void floodfill_recursive(int r, int c, int color, int row_num, int col_num)
{
    if ((r < 0 || r >= row_num || c < 0 || c >= col_num) // if out of bounds
        || grid[r][c] != color                           // wrong color
        || visited[r][c]                                 // already visited this square
    )
        return;

    visited[r][c] = true; // mark current square as visited
    curr_size++;          // increment the size for each square we visit

    // recursively call flood fill for neighboring squares
    floodfill_recursive(r, c + 1, color, row_num, col_num);
    floodfill_recursive(r, c - 1, color, row_num, col_num);
    floodfill_recursive(r - 1, c, color, row_num, col_num);
    floodfill_recursive(r + 1, c, color, row_num, col_num);
}

void floodfill_iterative(int sr, int sc, int color, int row_num, int col_num)
{
    stack<pair<int,int>> st;
    st.emplace(sr, sc);
    visited[sr][sc] = true;

    while (!st.empty())
    {
        auto [r, c] = st.top();
        st.pop();
        curr_size++;
        
        // IMP: DON'T CHECK AT TOP, CHECK BEFORE PUSHING AS OTHERWISE PUSH AND THEN CHECK WHICH IS SUBOPTIMAL AS ANYWAYS WE ARE PUSHING MULTIPLE TIMES
        if (c + 1 < col_num && !visited[r][c + 1] && grid[r][c + 1] == color)
            visited[r][c + 1] = true, st.emplace(r, c + 1); // IMP: COMMA OPERATOR EVALUATES ALL THE STATMENTS CHAINED BUT RETURNS ONLY FROM LAST STATEMENT, AND THUS CAN BE USED TO KEEP MULTIPLE ACTIONS IN ONE LINE ALTHOUGH ITS NOT VERY READABLE THUS NOT CONVENTIONAL NOR SUGGESTED
        if (c - 1 >= 0 && !visited[r][c - 1] && grid[r][c - 1] == color)
            visited[r][c - 1] = true, st.emplace(r, c - 1);
        if (r - 1 >= 0 && !visited[r - 1][c] && grid[r - 1][c] == color)
            visited[r - 1][c] = true, st.emplace(r - 1, c);
        if (r + 1 < row_num && !visited[r + 1][c] && grid[r + 1][c] == color)
            visited[r + 1][c] = true, st.emplace(r + 1, c);
    }
}
