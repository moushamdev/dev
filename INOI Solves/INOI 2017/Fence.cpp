// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/TINOI17A

#include <bits/stdc++.h>
using namespace std;

#define SPARSE_REPRESENTATION

#ifdef BRUTE_FORCE

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, N;
    cin >> R >> C >> N;

    vector<vector<bool>> farm(R + 2, vector<bool>(C + 2));
    for (int i = 0; i < N; i++)
    {
        int r, c;
        cin >> r >> c;

        farm[r][c] = true;
    }

    vector<vector<bool>> vis(R + 2, vector<bool>(C + 2));
    long long longest_fence = 0;
    for (int r = 1; r <= R; r++)
        for (int c = 1; c <= C; c++)
            if (farm[r][c] && (!vis[r][c]))
            {
                long long fence = 0;

                stack<pair<int, int>> st;
                st.emplace(r, c);
                vis[r][c] = true;

                while (!st.empty())
                {
                    auto [row, col] = st.top();
                    st.pop();

                    if (!farm[row - 1][col])
                        fence++;
                    else if (!vis[row - 1][col])
                    {
                        st.emplace(row - 1, col);
                        vis[row - 1][col] = true;
                    }

                    if (!farm[row + 1][col])
                        fence++;
                    else if (!vis[row + 1][col])
                    {
                        st.emplace(row + 1, col);
                        vis[row + 1][col] = true;
                    }

                    if (!farm[row][col - 1])
                        fence++;
                    else if (!vis[row][col - 1])
                    {
                        st.emplace(row, col - 1);
                        vis[row][col - 1] = true;
                    }
                    if (!farm[row][col + 1])
                        fence++;
                    else if (!vis[row][col + 1])
                    {
                        st.emplace(row, col + 1);
                        vis[row][col + 1] = true;
                    }
                }

                longest_fence = max(longest_fence, fence);
            }

    cout << longest_fence << '\n';
    return 0;
}

#endif

#ifdef SPARSE_REPRESENTATION

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, N;
    cin >> R >> C >> N;

    set<pair<int, int>> cultivated;
    for (int i = 0; i < N; i++)
    {
        int R, C;
        cin >> R >> C;

        cultivated.emplace(R, C);
    }

    long long longest_fence = 0;
    set<pair<int, int>> vis;
    for (auto [r, c] : cultivated)
        if (!vis.count({r, c}))
        {
            long long fence = 0;

            stack<pair<int, int>> st;
            st.emplace(r, c);
            vis.emplace(r, c);

            while (!st.empty())
            {
                auto [row, col] = st.top();
                st.pop();

                if (!cultivated.count({row - 1, col}))
                    fence++;
                else if (!vis.count({row - 1, col}))
                {
                    st.emplace(row - 1, col);
                    vis.emplace(row - 1, col);
                }

                if (!cultivated.count({row + 1, col}))
                    fence++;
                else if (!vis.count({row + 1, col}))
                {
                    st.emplace(row + 1, col);
                    vis.emplace(row + 1, col);
                }

                if (!cultivated.count({row, col - 1}))
                    fence++;
                else if (!vis.count({row, col - 1}))
                {
                    st.emplace(row, col - 1);
                    vis.emplace(row, col - 1);
                }
                if (!cultivated.count({row, col + 1}))
                    fence++;
                else if (!vis.count({row, col + 1}))
                {
                    st.emplace(row, col + 1);
                    vis.emplace(row, col + 1);
                }
            }

            longest_fence = max(longest_fence, fence);
        }

    cout << longest_fence << '\n';
    return 0;
}

#endif
