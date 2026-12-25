// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=944

#include <bits/stdc++.h>
using namespace std;

#define MAX_INT_LIM (int)1e9
#define MIN_INT_LIM 0

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("fenceplan.in", "r", stdin);
    freopen("fenceplan.out", "w", stdout);

    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> cows(N + 1); // 1-indexed
    for (int i = 1; i <= N; i++)
        cin >> cows[i].first >> cows[i].second;

    vector<vector<int>> adj(N + 1); // 1-indexed
    for (int i = 0; i < M; i++)
    {
        int a, b;
        cin >> a >> b;

        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }

    vector<bool> vis(N + 1);
    int min_perim = MAX_INT_LIM;
    // int min_x = MAX_INT_LIM, max_x = MIN_INT_LIM,
    //             min_y = MAX_INT_LIM, max_y = MIN_INT_LIM;
    // int alpha, beta, gamma, theta;
    for (int i = 1; i <= N; i++)
        if (!vis[i])
        {
            stack<int> st;
            st.emplace(i);
            int min_x = MAX_INT_LIM, max_x = MIN_INT_LIM,
                min_y = MAX_INT_LIM, max_y = MIN_INT_LIM;

            while (!st.empty())
            {
                int tp = st.top();
                st.pop();
                vis[tp] = true;

                min_x = min(min_x, cows[tp].first);
                max_x = max(max_x, cows[tp].first);
                min_y = min(min_y, cows[tp].second);
                max_y = max(max_y, cows[tp].second);

                for (const int &neighbor : adj[tp])
                    if (!vis[neighbor])
                        st.emplace(neighbor);
            }

            // if ((max_y - min_y) + (max_x - min_x) < min_perim)
            // {
            //     min_perim = (max_y - min_y) + (max_x - min_x);

            //     alpha = min_x;
            //     beta = max_x;
            //     gamma = min_y;
            //     theta = max_y;
            // }

            min_perim = min(min_perim, ((max_y - min_y) + (max_x - min_x)) << 1);
        }

    cout << min_perim;
    // cout << min_perim << '\n'
    //      << alpha << ' ' << beta << '\n'
    //      << gamma << ' ' << theta;
    return 0;
}
