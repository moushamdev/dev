// Problem Link: https://cses.fi/problemset/task/1132

#include <bits/stdc++.h>
using namespace std;

/*
For every node x, we need the max distance to any other node in the tree.
In a tree, the farthest node form x lies either:
    1. Inside x's subtree (going down), or
    2. Outisde x's subtree (going up through its parent and possibly into another branch)
*/

/*
IMP: BFS DIAMETER TRICK CAN BE USED AS FOR THIS PROBLEM BUT TREE DP (REROOTING) IS GENERAL APPROACH FOR THESE PROBLEMS
     If the diameter of the tree are marked by endpoints A, B then for any node x in the tree, the farthest node is one of A or B only
*/

constexpr int MAXN((int)2e5 + 1);

vector<int> graph[MAXN];
int fir[MAXN], sec[MAXN], ans[MAXN];
// fir[x] = longest ditance from x going down into its subtree
// sec[x] = second longest ditance form x going down
// ans[x] = final ans. for node x

void dfs1(int node = 1, int parent = 0)
{
    for (int child : graph[node])
        if (child != parent)
        {
            dfs1(child, node); // First solve DP for child subtree
            int cand = fir[child] + 1;

            if (cand > fir[node])
            {
                sec[node] = fir[node];
                fir[node] = cand;
            }
            else if (cand > sec[node])
                sec[node] = cand;
        }
}

void dfs2(int node = 1, int parent = 0, int to_p = 0) // to_p: longest distance from node to any node outisde its subtree
{
    ans[node] = max(fir[node], to_p);
    for (int child : graph[node])
        if (child != parent)
            if (fir[child] + 1 == fir[node])
                // longest path through subtree of node passes throuh child thus we need sec[node] as fir[node] doesn't work
                dfs2(child, node, max(to_p, sec[node]) + 1);
            else
                // longest path through subtree of node passes throuh some other than child so we take fir[node]
                dfs2(child, node, max(to_p, fir[node]) + 1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;

        graph[u].emplace_back(v);
        graph[v].emplace_back(u);
    }

    dfs1();
    dfs2();

    for (int i = 1; i <= n; i++)
        cout << ans[i] << " \n"[i == n];

    return 0;
}
