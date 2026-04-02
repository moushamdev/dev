// Lowest Common Ancestor (LCA) -> NOTE: There are multiple methods

#include <bits/stdc++.h>
using namespace std;

#define solution1_n

#ifdef solution1_n

vector<vector<int>> tree; // 1-indexed
vector<int> parents;
bool ran = false;

void dfs(int root, int par = 0)
{
    parents[root] = par;
    for (int child : tree[root])
        if (child != par)
            dfs(child, root);
}

vector<int> path(int ind)
{
    vector<int> res;
    while (ind != 0)
    {
        res.emplace_back(ind);
        ind = parents[ind];
    }

    return res;
}

int lca(int ind1, int ind2)
{
    if (!ran)
    {
        parents.assign(tree.size(), 0); // resize resizes the vector while keeping the elements present while assign completely reassigns the elements -> assign always needs value although value is optional for resize
        dfs(1);
        ran = true;
    }

    vector<int> path1 = path(ind1), path2 = path(ind2);
    reverse(path1.begin(), path1.end()), reverse(path2.begin(), path2.end());
    bool path1_small = false;
    if (path1.size() > path2.size())

    for (int i = 0, n = min(path1.size(), path2.size()); i < n; i++)
        if (path1[i] != path2[i])
            return path1[i - 1];
    path1.back(); 
}

#endif