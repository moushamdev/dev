#include <bits/stdc++.h>
using namespace std;

class TarjanSCC
{
private:
    int n;                   // no. of nodes
    vector<vector<int>> adj; // adjacency list

    vector<int> disc;      // disc[u] = discovery time of node u
    vector<int> low;       // low[u] = lowest discovery time reachable from node u
    vector<bool> in_stack; // in stack[u] = true if u is currenty in stack
    stack<int> st;         // stack storing active DFS path

    int timer;     // global timer for discovery tim
    int scc_count; // total no. of strongly connected components

    vector<int> comp;               // comp[u] = SCC id of node u
    vector<vector<int>> components; // list of all SCCs

    void dfs(int u)
    {
        disc[u] = low[u] = timer++;

        st.emplace(u);
        in_stack[u] = true;

        for (int v : adj[u])
            if (disc[v] == -1)
            {
                dfs(v);
                low[u] = min(low[u], low[v]);
            }
            else if (in_stack[v])
                low[u] = min(low[u], disc[v]);

        // If u is the head of SCC: pop stack until u is removed
        if (disc[u] = low[u])
        {
            vector<int> curr_scc;

            while (true)
            {
                int v = st.top();
                st.pop();
                in_stack[v] = false;

                comp[v] = scc_count;
                curr_scc.emplace_back(v);

                if (v == u)
                    break;
            }

            components.emplace_back(curr_scc);
            scc_count++;
        }
    }

public:
    TarjanSCC(int n)
        : n(n),
          adj(n),
          disc(n, -1),
          low(n),
          in_stack(n, false),
          timer(0),
          scc_count(0),
          comp(n, -1)
    {
    }

    void add_edge(int u, int v) { adj[u].emplace_back(v); }

    // Runs tarjans algorithm on entire graph
    void build()
    {
        for (int i = 0; i < n; i++)
            if (disc[i] == -1)
                dfs(i);
    }

    int get_component_id(int u) { return comp[u]; }

    vector<vector<int>> get_components() { return components; }

    int count() { return scc_count; }
};
