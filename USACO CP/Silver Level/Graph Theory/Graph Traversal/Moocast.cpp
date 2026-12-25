// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=668

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    int N;
    cin >> N;

    vector<array<int, 3>> cows(N);
    for (auto &[x, y, p] : cows)
        cin >> x >> y >> p;

    vector<vector<int>> adj(N);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (j != i)
            {
                int x = abs(cows[i][0] - cows[j][0]);
                x *= x;
                int y = abs(cows[i][1] - cows[j][1]);
                y *= y;

                int p = cows[i][2];
                if ((1LL * p * p) >= (x + y))
                    adj[i].emplace_back(j);
            }

    int mxm = 0;
    for (int i = 0; i < N; i++)
    {
        vector<bool> vis(N);
        int ct = 0;

        // dfs
        stack<int> st;
        st.emplace(i);
        vis[i] = true;
        ct++;

        while (!st.empty())
        {
            int curr = st.top();
            st.pop();

            for (const int &neighbor : adj[curr])
            {
                if (!vis[neighbor])
                {
                    st.emplace(neighbor);
                    vis[neighbor] = true;
                    ct++;
                }
            }
        }

        mxm = max(mxm, ct);
    }

    cout << mxm;
    return 0;
}
