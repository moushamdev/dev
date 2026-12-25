// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/INOI1601

#include <bits/stdc++.h>
using namespace std;

#define MIN_LIM ((int)-1e9)

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++)
        cin >> A[i];

    vector<vector<int>> adj(N + 1);
    int root;
    for (int i = 1; i <= N; i++)
    {
        int par;
        cin >> par;

        if (par == -1)
            root = i;
        else
            adj[par].emplace_back(i);
    }

    int res = MIN_LIM;

    // DFS
    stack<pair<int, int>> st; // node, max
    st.emplace(root, A[root]);

    while (!st.empty())
    {
        auto [u, max_u] = st.top();
        st.pop();

        for (const int &v : adj[u])
        {
            int val = A[v];
            st.emplace(v, max(val, max_u));
            res = max({res, max_u - val});
        }
    }

    cout << res << '\n';
    return 0;
}
