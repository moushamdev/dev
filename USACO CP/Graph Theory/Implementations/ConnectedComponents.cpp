#include <bits/stdc++.h>
using namespace std;

int conn_comp(const vector<vector<int>> &adj_list) // adj_list is 1-indexed
{
    int n = adj_list.size();
    vector<bool> vis(n);
    int comp = 0;
    for (int i = 1; i < n; i++)
    {
        // DFS on the index
        if (vis[i])
            continue;
        else
        {
            stack<int> st;
            st.emplace(i);

            while (!st.empty())
            {
                int v = st.top();
                st.pop();
                if (vis[v])
                    continue;
                vis[v] = true;

                for (const int &neighbor : adj_list[v])
                    if (!vis[neighbor])
                    st.emplace(neighbor);
            }
            comp += 1;
        }
    }

    return comp;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, e;
    cin >> n >> e;
    vector<vector<int>> adj_list(n + 1);

    while (e--)
    {
        int v1, v2;
        cin >> v1 >> v2;

        adj_list[v1].emplace_back(v2);
        adj_list[v2].emplace_back(v1);
    }

    cout << conn_comp(adj_list) << '\n';

    return 0;
}
