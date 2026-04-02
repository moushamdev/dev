#include <bits/stdc++.h>
using namespace std;

#define solution_optimizedFloyd

#ifdef solution_dfs

// IMP: FOR DIRECTED GRAPHS CONNECTEDNESS ISN'T THAT EASY TO THINK ABOUT, THINK CAREFULLY BEFORE IMPLEMENTING, LIKE IN THIS QUESTION A vis ARRAY OF TYPE bool AIN'T ENOUGH

vector<int> dfs(const vector<int> &adj, int len)
{
    vector<int> res(len, -1);
    vector<short> state(len, 0); // 0 = unvisited, 1 = visiting, 2 = done

    for (int i = 0; i < len; i++)
        if (state[i] == 0)
        {
            stack<pair<int, bool>> st; // index of insertion, state -> state = false means just inserted and state = true means processed
            st.emplace(i, false);
            state[i] = 1;

            int cycle = -1;
            bool out_cycle = false;
            while (!st.empty())
            {
                auto &[v, processed] = st.top();

                // Write processed code after writing the else part for better understanding
                if (processed)
                {
                    if (cycle == -1) // The adj[v] is processed in some previous component
                        res[v] = res[adj[v]];
                    else if (!out_cycle)
                    {
                        res[v] = v;
                        if (v == cycle)
                            out_cycle = true;
                    }
                    else
                        res[v] = cycle;

                    state[v] = 2;
                    st.pop();
                }
                else
                {
                    processed = true;
                    int next = adj[v];
                    if (state[next] == 0)
                        st.emplace(next, false), state[next] = 1;
                    else if (state[next] == 1)
                        cycle = next;
                }
            }
        }

    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; // no. of naughty students
    cin >> n;

    vector<int> adj(n);
    for (int i = 0; i < n; i++)
        cin >> adj[i], adj[i]--;

    vector<int> ans = dfs(adj, n);

    for (int i = 0; i < n - 1; i++)
        cout << ans[i] + 1 << ' ';
    cout << ans[n - 1] + 1 << '\n';

    return 0;
}

#endif

#ifdef solution_floyd

void fill_radj(int x, const vector<vector<int>> &radj, vector<int> &ans)
{
    for (const int &child : radj[x]) // IMP: AS radj IS PASSED AS A const REFERENCE SO WE CAN'T CREATE NON-CONST REFERENCE (int &child) WE NEED const int& child
        if (ans[child] == -1)        // fill_radj is called for all nodes of cycle so this check is essential so that we don't go to answered vertices again (e.g. as second vertex in cycle has 1st vertex in cycle to be its reverse, and withotu this check it would go to reverses of 1st cycle node and mark their ans to be node second which is false
            ans[child] = ans[x], fill_radj(child, radj, ans);
}

void floyd(int x, vector<int> &ans, const vector<int> &adj, const vector<vector<int>> &radj)
{
    int y = x;

    // find cycle using floyd's algorithm
    do
    {
        x = adj[x];
        y = adj[adj[y]];
    } while (y != x);

    // set ans[x] = x for all x along cycle
    do
    {
        ans[x] = x;
        x = adj[x];
    } while (y != x);

    // set ans for all x not along cycle
    do
    {
        fill_radj(x, radj, ans);
        x = adj[x];
    } while (y != x);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> adj(n), ans(n, -1);
    vector<vector<int>> radj(n);

    for (int &elt : adj)
        cin >> elt, elt--;

    for (int i = 0; i < n; i++)
        radj[adj[i]].emplace_back(i);

    for (int i = 0; i < n; i++)
        if (ans[i] == -1)
            floyd(i, ans, adj, radj);

    for (int i = 0; i < n - 1; i++)
        cout << ans[i] + 1 << ' ';
    cout << ans[n - 1] + 1 << '\n';

    return 0;
}

#endif

#ifdef solution_optimizedFloyd

// Same as normal floyd, just that we don't need any radj array as we simply find cycle first and then fill the non cycle as well as cycle part using 2 pointer concept

vector<int> adj, res; // 1-indexed

// fill up all vertices from curr to first cycle as first cycle ans is already calculated in res -> Outside cycle part
void fill_up(int curr, int first_cycle)
{
    while (curr != first_cycle)
    {
        res[curr] = res[first_cycle];
        curr = adj[curr];
    }
}

void floyd(int curr)
{
    int a = adj[curr], b = adj[adj[curr]];

    // find cycle using floyd's algo
    while (a != b)
    {
        if (res[a] != -1)
        {
            fill_up(curr, a);
            return;
        }
        a = adj[a];
        b = adj[adj[b]];
    }

    // finding cycle first
    a = curr;
    while (a != b)
        a = adj[a], b = adj[b];

    // out of cycle part ans loaded into res
    int cycle_first = a;
    a = curr;
    while (a != cycle_first)
        res[a] = cycle_first, a = adj[a];

    // handle the cycle part
    a = cycle_first;
    do
    {
        res[a] = a;
        a = adj[a];
    } while (a != cycle_first);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    adj.resize(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> adj[i];

    res.resize(n + 1, -1);
    for (int i = 1; i <= n; i++)
        if (res[i] == -1)
            floyd(i);

    for (int i = 1; i <= n; i++)
        cout << res[i] << " \n"[i == n]; // " \n"[i == n] is a compact way to write ' ' for all except for i == n where we do \n as " \n" is treated as a const char[] so operator[] evaluates which char to cout

    return 0;
}

#endif
