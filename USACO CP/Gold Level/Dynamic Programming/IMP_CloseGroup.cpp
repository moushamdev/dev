// Problem Link: https://atcoder.jp/contests/abc187/tasks/abc187_f

#include <bits/stdc++.h>
using namespace std;

constexpr int N_MAX(18);
constexpr int POWER_MAX(1 << N_MAX);

int adj[N_MAX]; // adjacency list represented as bitmask, like adj[i] is bitmask of N bits such that jth bit 1 means it is having connection with jth vertex
// NOTE: although it doesn't matter if i is consider adjacent to i but cleaner to have no i - i edge as i - i mathematically is self loop which doesn't exist unless said so
int dp[POWER_MAX]; // int dp[POWER]{[0 ... POWER] = INT_MAX}; -> Invalid in C++ as this is only valid for a GNU C extension

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    for (int i = 0; i < M; i++)
    {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        // update adjacency list with connection between u and v
        adj[u] |= 1 << v;
        adj[v] |= 1 << u;
    }

    int power = 1 << N;
    fill(dp + 1, dp + power, INT_MAX);

    // Phase 1: Check if all nodes in mask form one clique (subset of vertices where each vertex directly connected to every other vertex in that subset)
    for (int mask = 1; mask < power; mask++) //
    {
        bool connected = true;
        for (int u = 0; u < N; u++)
        {
            if ((mask >> u) & 1)
            {
                // check if u is connected to all other nodes in mask
                if (((adj[u] | (1 << u)) & mask) != mask) // IMP: FOR BITWISE OPERATORS, MAKE SURE TO USE () AS THEY MAY HAVE LESS OPERATOR PRECEDENCE THAN EVEN = OR !=
                {
                    connected = false;
                    break;
                }
            }
        }

        if (connected)
            dp[mask] = 1;
        else
        {
            // Phase 2: For every mask, we split into 2 parts, mask = submask + subset and we do dp[mask] = min(dp[mask], dp[submask] + dp[subset]) for all possible pairs of submask and subset
            for (int submask = mask; submask; submask = (submask - 1) & mask) // (submask - 1) & mask unsets the rightmost set bit
            {
                int subset = mask ^ submask;

                dp[mask] = min(dp[mask], dp[subset] + dp[submask]);
            }
        }
    }

    cout << dp[power - 1];
    return 0;
}
