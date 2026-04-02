#include <bits/stdc++.h>
using namespace std;

/*
Goal of an Euler Tour (DFS in-out time) is to convert a tree's subtree structure into contiguos ranges so that subtree queries and ancestor checks reduce to simple range questions

Every node u gets an interval: [start[u], end[u])
All nodes in u's subtree appear inside this interval
No node outisde the subtree appears inside it

Once subtrees become intervals, tree problems turn into array problems
    1. Subtree query: Sum/min/max/count over subtree of u
    2. Ancestor check: u is ancestor of v iff start[u] <= start[v] && end[v] <= end[u]
    3. Subtree size: subtree_size[u] = end[u] - start[u]
    4. Flattening the tree: The DFS order is the tree, but in array form
*/

vector<vector<int>> adj;
vector<int> start, last;

int timer = 0;

void euler_tour_recursive(int u, int par) // For general graph we need vis array instead of just par
{
    start[u] = timer++; // Entry time

    for (int v : adj[u])
        if (v != par)
            euler_tour_recursive(v, u);

    last[u] = timer;
}

void euler_tour_iterative(int root)
{
    stack<tuple<int, int, int>> st; // stack stores: (node, parent, state)
    st.emplace(root, -1, 0);

    while (!st.empty())
    {
        auto [u, par, state] = st.top();
        
        if (state == 0)
        {
            start[u] = timer++;
            get<2>(st.top()) = 1;

            // If we do, for (int v : adj[u]) then since stack is LIFO so we process the last child first so instead we iterate in reverse order
            for (int i = (int)adj[u].size() - 1; i >= 0; i--)
            {
                int v = adj[u][i];
                if (v != par)
                    st.emplace(v, u, 0);
            }
        }
        else
        {
            last[u] = timer;
            st.pop();
        }
    }
}
