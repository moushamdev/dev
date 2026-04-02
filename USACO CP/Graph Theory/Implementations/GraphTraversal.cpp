#include <bits/stdc++.h>
using namespace std;

void dfs_recursive(int vertex, const vector<vector<pair<int, int>>> &graph, vector<bool> &vis) // Can't use static vector<bool> vis inside the function itself as the function can be used for dfs of multiple graphs; so for saving vis as we can't make refresh it every time of iterating through vertices as we do full dfs (through all connected components)
{
    // SECTION 1: Take action on vertex after entering the vertex
    if (vis[vertex])
        return; // To return while Full DFS
    vis[vertex] = true;

    for (const auto &neighbor : graph[vertex])
    {
        // SECTION 2: Take action on the neighbor before entering the neighbor node
        if (!vis[neighbor.first]) // Not required but better not to even call the function -> We can remove the if check at top if we use this and instead just use this and while full dfs do the dfs for node only if unvisited i.e. check before calling dfs inside main
            dfs_recursive(neighbor.first, graph, vis);
        // SECTION 3: Take action on the neighbor after exiting the neighbor node
    }
    // SECTION 4: Take action on vertex before exiting the vertex
}

void dfs_iterative(int start, const vector<vector<pair<int, int>>> &graph, vector<bool>& vis)
{
    stack<int> st;
    st.emplace(start);

    while (!st.empty())
    {
        int v = st.top();
        st.pop();
        if (vis[v]) continue;
        vis[v] = true;

        // Process v here (equivalent to recursive entry action)

        // Push neighbors
        for (const auto& neighbor : graph[v])
        {
            int u = neighbor.first;
            if (!vis[u])
                st.emplace(u);
        }

        // Post-visit actions are not naturally supporte in simple iterative DFS
    }
}

void bfs(int source, const vector<vector<pair<int, int>>>& graph, vector<bool>& vis)
{
    queue<int> q;
    q.emplace(source);
    vis[source] = true;

    while (!q.empty())
    {
        int curr_v = q.front();
        q.pop();
        
        for (const auto& neighbor : graph[curr_v])
            if (!vis[neighbor.first])
            {
                vis[neighbor.first] = true;
                q.emplace(neighbor.first);
            }
    }
}
