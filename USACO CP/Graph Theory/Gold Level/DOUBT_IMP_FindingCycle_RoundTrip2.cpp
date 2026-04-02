// Problem Link: https://cses.fi/problemset/task/1678

#include <bits/stdc++.h>
using namespace std;

#define solution_USACO

#ifdef solution_DOUBT

#define IMP "IMPOSSIBLE\n"

int n, m;
vector<vector<int>> adj;
vector<int> states, par;

pair<bool, vector<int>> dfs(int src)
{
    vector<int> res;
    stack<pair<int, bool>> st;
    st.emplace(src, 0);
    states[src] = 1;

    int cycle_meet = -1;

    while (!st.empty())
    {
        auto [v, state] = st.top(); // Don't take as reference as you may pop resulting in dangling references

        if (state)
        {
            states[v] = 2;
            st.pop();
            if (cycle_meet != -1)
            {
                res.emplace_back(v);
                if (v == cycle_meet)
                {
                    reverse(res.begin(), res.end());
                    res.emplace_back(cycle_meet);
                    return {true, res};
                }
                int parent = par[v];
                while (!st.empty() && st.top().first != parent)
                    st.pop(); // NOTE: While popping always check if empty
            }
        }
        else
        {
            st.top().second = 1;
            for (int neighbor : adj[v])
            {
                if (states[neighbor] == 0)
                {
                    states[neighbor] = 1;
                    par[neighbor] = v;
                    st.emplace(neighbor, 0);
                    break;
                }
                else if (states[neighbor] == 1)
                {
                    // reconstruct immediately using parent[]
                    vector<int> res;
                    res.push_back(neighbor);
                    for (int x = v; x != neighbor; x = par[x])
                        res.push_back(x);
                    res.push_back(neighbor);
                    reverse(res.begin(), res.end());
                    return {true, res};
                }
            }
        }
    }

    return {false, {}}; // IMP NOTE: return is necessary at end as even if as per question in the conditions previosuly, return will be executed still for compiler safety this return is required
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.resize(n);
    par.resize(n);
    states.resize(n);

    while (m--)
    {
        int a, b;
        cin >> a >> b;

        adj[--a].emplace_back(--b);
    }

    for (int i = 0; i < n; i++)
        if (states[i] == 0)
        {
            auto [cycle, vec] = dfs(i);
            if (cycle)
            {
                size_t len = vec.size();
                cout << len << '\n';
                for (size_t i = 0; i < len - 1; i++)
                    cout << vec[i] + 1 << ' ';
                cout << vec[len - 1] + 1 << '\n';

                return 0;
            }
        }

    cout << IMP;
    return 0;
}

#endif

#ifdef solution_USACO

#define IMP "IMPOSSIBLE\n"

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> graph;
vector<bool> visited, on_stack;
vector<int> cycle;

bool dfs(int node) // Performs dfs from node to find cycle -> true if cycle is being built and false only if cycle built completely or doesn't exist (if cycle exists can be checked from if cycle is empty)
{
    visited[node] = on_stack[node] = true;

    for (int next : graph[node])
    {
        if (on_stack[next])
        {
            cycle.emplace_back(node); // start cycle
            on_stack[node] = on_stack[next] = false; // cycle's start is deliberately removed from stack to differentiate the ending of cycle

            return true;
        }
        else if (!visited[next])
        {
            if (dfs(next))
            {
                // continue cycle
                if (on_stack[node])
                {
                    cycle.emplace_back(node);
                    on_stack[node] = false;

                    return true;
                }
                else
                {
                    // found cycle start 
                    cycle.emplace_back(node);

                    return false;
                }
            }

            if (!cycle.empty())
                return false; // finished with cycle
        }
    }

    // Only when no cycle found
    on_stack[node] = false;
    return false;
}

int main()
{
    int n, m;
    cin >> n >> m;

    graph = vector<vector<int>>(n);
    for (int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;
        graph[a - 1].emplace_back(b - 1);
    }

    visited = vector<bool>(n);
    on_stack = vector<bool>(n);

    for (int i = 0; cycle.empty() && i < n; i++)
        dfs(i);

    if (cycle.empty())
        cout << "IMPOSSIBLE" << endl;
    else
    {
        reverse(cycle.begin(), cycle.end());

        cout << cycle.size() + 1 << "\n";
        for (int node : cycle)
        {
            cout << node + 1 << " ";
        }
        cout << cycle[0] + 1 << endl;
    }
}

#endif
