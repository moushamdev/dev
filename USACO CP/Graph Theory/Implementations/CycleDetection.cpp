#include <bits/stdc++.h>
using namespace std;

bool cycle_detect(const vector<vector<int>> &adj_list) // Consider 1-indexed graph
{
    int n = adj_list.size();
    vector<bool> vis(n);
    for (int i = 1; i < n; i++)
        if (!vis[i])
        {
            stack<pair<int, int>> st;
            st.emplace(i, -1);
            vis[i] = true;
            while (!st.empty())
            {
                auto [v, par] = st.top(); // NOTE: Way to declare and initlaize two variables
                st.pop();
                for (int neighbor : adj_list[v])
                {
                    if (!vis[neighbor])
                    {
                        vis[neighbor] = true;
                        st.emplace(neighbor, v);
                    }
                    else if (neighbor != par)
                        return true;
                }
            }
        }

    return false;
}
