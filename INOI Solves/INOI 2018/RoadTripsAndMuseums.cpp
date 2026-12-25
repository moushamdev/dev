// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/ROADTRIP

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        int N, M, K;
        cin >> N >> M >> K;

        vector<vector<int>> adj(N + 1);
        for (int i = 0; i < M; i++)
        {
            int u, v;
            cin >> u >> v;

            adj[u].emplace_back(v);
            adj[v].emplace_back(u);
        }

        vector<int> museums(N + 1);
        for (int i = 1; i <= N; i++)
            cin >> museums[i];

        vector<bool> vis(N + 1);
        vector<int> conn_comp;
        for (int i = 1; i <= N; i++)
            if (!vis[i])
            {
                stack<int> st;
                st.emplace(i);
                vis[i] = true;
                int total = museums[i];

                while (!st.empty())
                {
                    int city = st.top();
                    st.pop();

                    for (const int &nxt : adj[city])
                        if (!vis[nxt])
                        {
                            st.emplace(nxt);
                            vis[nxt] = true;
                            total += museums[nxt];
                        }
                }

                conn_comp.emplace_back(total);
            }

        int num_comp = conn_comp.size();
        if (num_comp < K)
            cout << "-1\n";
        else
        {
            sort(conn_comp.begin(), conn_comp.end());

            int res = 0;
            int half = K / 2;
            if (K % 2)
            {
                for (int i = 0; i < half; i++)
                    res += conn_comp[i];
                for (int i = 0, end = half + 1; i < end; i++)
                    res += conn_comp[num_comp - 1 - i];
            }
            else
            {
                for (int i = 0; i < half; i++)
                    res += conn_comp[i];
                for (int i = 0; i < half; i++)
                    res += conn_comp[num_comp - 1 - i];
            }

            cout << res << '\n';
        }
    }

    return 0;
}
