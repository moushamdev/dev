#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM:
A directed graph is given, need to output the minimum no. of edges that needs to be reversed to get a path from vertex 1 to N
*/

/*
IMP: For weighted graphs, we check multiple times using triangle inequality so we can't use visited array
     The 0-1 BFS is like dijkstra, the benefit is that in general dijkstra we need priority_queue but here in 0-1 BFS since BFS holds exactly 2 levels at once we can emplace at front or back which are the only possibilities which is ofc not the case in djikstra due to enabling any non negative weight of the edges
*/

int count(int from, int to, const vector<vector<pair<int, int>>> &adj_list)
{
    int n = adj_list.size();
    deque<int> dq; // For 0-1 BFS we need deque as we will need to push at front or back depending on weight 0 or 1
    vector<int> dist(n, INT_MAX);

    dq.emplace_front(from);
    dist[from] = 0;

    while (!dq.empty())
    {
        int u = dq.front();
        dq.pop_front();

        for (auto &[v, w] : adj_list[u])
        {
            if (dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                if (w == 0)
                    dq.emplace_front(v);
                else
                    dq.emplace_back(v);
            }
        }
    }

    return (dist[to] == INT_MAX ? -1 : dist[to]); // Returning -1 signifies there exists no path from 'form' to 'to' even after allowing edge direction reversal
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    /*
    IDEA:
    All original edges will have weight 0, and for each original edge we will have a reverse edge of weight 1
    Then we use 0-1 BFS to traverse the graph and get shortest path and the weight taken will be only cause of 1-weighed edges thus resulting in the no. of edges min required to be reversed to be the ans
    */
    // For 2 vertices u, v there may exist both u -> v and v -> u but that doesn't break the algorithm as in that case adjacency list contains path fo weight 0 and 1 both for both directions and thus bfs will automatically take care and get shortest path (i.e. use 0 weight path)

    int N, M;
    cin >> N >> M;

    vector<vector<pair<int, int>>> adj_list(N + 1); // 1-indexed
    while (M--)
    {
        int x, y;
        cin >> x >> y;
        adj_list[x].emplace_back(y, 0);
        adj_list[y].emplace_back(x, 1);
    }

    cout << count(1, N, adj_list) << '\n';
    return 0;
}