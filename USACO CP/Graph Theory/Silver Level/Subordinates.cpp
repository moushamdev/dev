// Problem Link: https://cses.fi/problemset/task/1674

#include <bits/stdc++.h>
using namespace std;

constexpr int ROOT(0);

vector<int> dfs(const vector<vector<int>> &adj, int root = ROOT)
{
    vector<int> res(adj.size());
    stack<pair<int, int>> st; // node, state -> state = 0 means processing, 1 means out
    st.emplace(root, 0);

    while (!st.empty())
    {
        auto [node, state] = st.top();

        if (state == 0)
        {
            st.top().second = 1;
            for (int child : adj[node])
                st.emplace(child, 0);
        }
        else
        {
            st.pop();
            res[node] = 1;
            for (int child : adj[node])
                res[node] += res[child];
        }
    }

    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++)
    {
        int connection;
        cin >> connection;
        connection--;

        adj[connection].emplace_back(i);
    }

    // For direct subordinates ans is no. of nodes it is conneceted to - 1 (the -1 is due to one connection to the parent)
    // But for subordinates we mean all subordinates be it direct or indirect => We need subtree size

    vector<int> subordinates = dfs(adj);
    for (int i = 0; i < n; i++)
        cout << subordinates[i] - 1 << (i == n - 1 ? '\n' : ' ');

    return 0;
}
