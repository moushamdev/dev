// Problem Link: https://leetcode.com/problems/network-delay-time/description/

#include <bits/stdc++.h>
using namespace std;

class Solution
{
    /*
    CONCEPT IDEA OF DIJKSTRA:
        1. When a node u is chosen with the min. tentative distance, that distance is final and will never improve
        2. The node with min. distance is safe to finalize, as node u with smallest dist[u] then any other path to u must go through a node >= dist[u] and edge weights >= 0 so no future relaxations can reduce dist[u]
    */
private:
    vector<int> dijkstra(int n, int src, const vector<vector<pair<int, int>>> &adj)
    {
        vector<int> dist(n + 1, INT_MAX);
        // priority_queue is max_heap by default by less<> so for min_heap we need greater<>
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq; // Defaults are vector<int> and less<> so we need to write them
        // dist, node

        dist[src] = 0;
        pq.emplace(0, src);

        while (!pq.empty())
        {
            auto [d, u] = pq.top();
            pq.pop();

            // If already found a better path, skip
            if (d > dist[u])
                continue; // In C++, priority_queue doesn't support decrease-key, so multiples entries for same node may exist so we have this extra dist array so we need to check this

            for (auto [v, w] : adj[u])
                if (dist[u] + w < dist[v])
                {
                    dist[v] = dist[u] + w;
                    pq.emplace(dist[v], v);
                }
        }

        return dist;
    }

public:
    int networkDelayTime(vector<vector<int>> &times, int n, int k)
    {
        // Build adjacency list
        vector<vector<pair<int, int>>> adj(n + 1); // to node, weight
        for (const auto &e : times)
        {
            int u = e[0], v = e[1], w = e[2]; // auto [u, v, w] = e; -> This can done for tuple only not arrays or so
            adj[u].emplace_back(v, w);
        }

        // Run dijkstra
        vector<int> dist = dijkstra(n, k, adj);

        int ans = 0; // IMP: QUESTION SAYS MIN TIME IT TAKES FOR ALL THE NODES TO RECEIEVE SIGNAL, I.E. FIND SHORTEST PATH FROM SOURCE TO ALL THE NODES AND THEN THEIR MAX, NOT MIN
        for (int i = 1; i <= n; i++)
        {
            if (dist[i] == INT_MAX)
                return -1; // IMP: QUESTION SAYS IF IT IS IMPOSSIBLE FOR SIGNAL TO REACH ALL N NODES, RETURN -1 I.E. EVEN IF A SINGLE NDOE CAN'T GET SIGNAL WE RETURN -1
            ans = max(ans, dist[i]);
        }

        return ans;
    }
};
