#include <bits/stdc++.h>
using namespace std;

// Depth is as easy in iterative as in recursive but height is a little complicated in iterative as in contrast to being automatic in recursion
pair<vector<int>, vector<int>> dfs_heightDepth(int root, const vector<vector<int>> &tree) // Considering tree to be 1-indexed and thus return vectors too 1-indexed
{
    int len = tree.size();
    vector<int> depth(len);
    vector<int> height(len);

    stack<tuple<int, int, int>> st;
    st.emplace(root, 0, 0);
    // No need to set depth[root] = 0 as it is auto set to 0

    while (!st.empty())
    {
        auto [node, par, state] = st.top();
        st.pop();

        // entering node
        if (state == 0)
        {
            st.emplace(node, par, 1); // exit later
            for (int child : tree[node])
                if (child != par)
                {
                    st.emplace(child, node, 0);
                    depth[child] = depth[node] + 1;
                }
        }
        // exiting node -> computing height
        else
        {
            int h = 0;
            for (int child : tree[node])
                if (child != par)
                    h = max(h, height[child] + 1);
            height[node] = h;
        }
    }

    return {depth, height};
}
