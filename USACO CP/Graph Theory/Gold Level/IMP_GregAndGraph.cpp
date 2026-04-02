#include <bits/stdc++.h>
using namespace std;

constexpr int INF((int)1e9);

/*
SOLUTION CONCEPT IDEA (Works as all vertices are ultimately deleted and cause input is offline):
    1. Do not process deletions, process reverse operations: additions -> Works as ultimately we remove all vertices, so we reverse de;etions, and add each vertex one by one, this works in correspondance to floyd warshall, as it is built on the principle that the distance estimates always become better as the level k increases
    2. We maintain dist[] adjacency matrix which we edit as,
            dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
       This works as we simply need to relax edges as we get one vertex one by one
    3. We keep alive[] array to keep data of which elements can now be taken from the graph and then for each addition of element get the sum in correspondance to updated dist[] and current alive[] and store sum in ans[] array
    4. Then we reverse ans array and output it
*/

/*
COMPLICATED PROBLEM IMPLEMENTATION
    1. State definition (invariant) -> Small incremental update -> Query via filter
    2. In this problem, define invariant in one line first which is most essential for understanding the problem and thus implementing it properly,
            dist[i][j] = shortest path from i to j using only currently allowed vertices
       This must be true all time
    3. Define how the state changes,
            dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
    4. Then use filter like here we use alive[]
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> dist(n, vector<int>(n, INF));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> dist[i][j];

    vector<int> deletions(n);
    for (int index = n - 1; index >= 0; index--)
        cin >> deletions[index], --deletions[index]; // Reverse insert -> then make deletions[index] 0-indexed as input is 1-indexed

    vector<long long> ans(n); // Needs to reversed afterwards
    vector<bool> alive(n);    // alive[v] = true if vertex v is currently present in the graph

    for (int idx = 0; idx < n; idx++)
    {
        int k = deletions[idx];
        alive[k] = true;

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]); // relax distances w/o considering presence

        long long sum = 0; // Now consider active vertices and accoridngly take sum

        for (int i = 0; i < n; i++)
            if (alive[i])
                for (int j = 0; j < n; j++)
                    if (alive[j])
                        sum += dist[i][j];

        ans[idx] = sum;
    }

    for (int i = n - 1; i >= 0; i--)
        cout << ans[i] << (i == 0 ? '\n' : ' ');

    return 0;
}
