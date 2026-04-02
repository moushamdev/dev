#include <bits/stdc++.h>
using namespace std;

// Code is 1-indexed
int count_cycles(int N, const vector<int> &next_node)
{
    vector<int> state(N + 1, 0);
    // 0 = unvisited, 1 = visiting, 2 = processed

    int cycles = 0;

    function<void(int)> dfs = [&](int v)
    {
        state[v] = 1;
        int u = next_node[v];

        if (state[u] == 0)
            dfs(u);
        else if (state[u] == 1)
            // back-edge → one new cycle
            cycles++;

        state[v] = 2;
    };

    for (int i = 1; i <= N; i++)
        if (state[i] == 0)
            dfs(i);

    return cycles;
}
