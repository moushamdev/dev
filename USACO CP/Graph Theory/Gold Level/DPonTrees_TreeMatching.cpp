// Problem Link: https://cses.fi/problemset/task/1130

#include <bits/stdc++.h>
using namespace std;

#define solution_greedy

#ifdef solution_DP

constexpr int MAXN(2e5);
constexpr int STATES(2);

vector<int> adj[MAXN];
int dp[MAXN][STATES]; // dp[u][0] means max no. of matching edges in the subtree of u given that u is not matched with its parent
                      // dp[u][1] means max no. of matching edges in the subtree of u given that u is matched with its parent

void dfs(int u, int p)
{
    int base = 0;
    
    // First assume u matches with no child
    for (int v : adj[u])
        if(v != p)
        {
            dfs(v, u);
            base += dp[v][0];
        }

    dp[u][1] = base; // u already matched to parent

    dp[u][0] = base; // u is free, initially match no child
    // Try matching with exactly one child
    for (int v : adj[u])
        if (v != p)
            dp[u][0] = max(dp[u][0], base - dp[v][0] + dp[v][1] + 1);
}                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i < n; i++)
    {
        int a, b;
        cin >> a >> b;

        adj[--a].emplace_back(--b);
        adj[a].emplace_back(b);
    }

    dfs(0, -1);
    cout << dp[0][0] << '\n';
    return 0;
}
#endif

#ifdef solution_greedy

constexpr int MX(2e5);

int n;
vector<int> adj[MX];
bool done[MX]; // done[u] = true -> u is already matched with some neighbor
int ans = 0; // no. of edges in the matching

/*
1. Run a DFS
2. Process children before parent -> POSTORDER
3. When returning a child: if parent and child are both free, match them immediately
*/

void dfs(int par, int u)
{
    for (int v : adj[u])
        if ( v != par)
        {
            dfs(u, v);

            // waiting can never increase total matches it will be worse or equal
            if (!done[v] && !done[u])
            {
                done[u] = true;
                done[v] = true;
                ans++;
            }
        }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for (int i = 0; i < n - 1; i++)
    {
        int a, b;
        cin >> a >> b;

        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }

    dfs(-1, 1);
    cout << ans << '\n';
    return 0;
}

#endif
