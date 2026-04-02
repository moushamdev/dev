#include <bits/stdc++.h>
using namespace std;

// Precompute subtree sum for all nodes, and no. of even values of nodes too in the subtree for each node

#define recursive

#ifdef recursive

vector<pair<int, vector<int>>> tree;
vector<int> sum, even;

void precompute(int root, int par = 0) // tree considered to be 1-indexed
{
    sum[root] = tree[root].first;
    even[root] = tree[root].first % 2 == 0 ? 1 : 0;

    for (int child : tree[root].second)
        if (child != par)
        {
            precompute(child, root);

            sum[root] += sum[child];
            even[root] += even[child];
        }
}

#endif

#ifdef iterative

pair<vector<int>, vector<int>> precompute(int root, const vector<pair<int, vector<int>>> &tree) // tree is 1 indexed and each node has the adjacency list storing its index but before adjacency list we have its value too i.e. each element of the tree is pair of value, adjacency list of the node
{
    int len = tree.size();
    vector<int> sum(len), even(len);

    stack<array<int, 3>> st; // node index, parent, state
    st.emplace(root, 0, 0);  // State: 0 -> inserted, 1 -> retreiving

    while (!st.empty())
    {
        auto [node, par, state] = st.top();

        if (state == 0)
        {
            st.top()[2] = 1;
            for (int neighbor : tree[node].second)
                if (neighbor != par)
                    st.emplace(neighbor, node, 0);
        }
        else
        {
            st.pop();
            sum[node] = tree[node].first;
            even[node] = sum[node] % 2 == 0 ? 1 : 0;
            for (int neighbor : tree[node].second)
                if (neighbor != par)
                {
                    sum[node] += sum[neighbor];
                    even[node] += even[neighbor];
                }
        }
    }

    return {sum, even};
}

#endif