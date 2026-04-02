// Problem Link: https://codeforces.com/problemset/problem/1245/D

#include <bits/stdc++.h>
using namespace std;

struct City
{
public:
    int x, y; // coordinates
    long long c;    // power station cost
    long long k;    // connection coefficient
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<City> cities(n);
    for (int i = 0; i < n; i++)
        cin >> cities[i].x >> cities[i].y;
    for (int i = 0; i < n; i++)
        cin >> cities[i].c;
    for (int i = 0; i < n; i++)
        cin >> cities[i].k;

    vector<long long> dist(n); // cheapest known cost to power city i currently
    for (int i = 0; i < n; i++)
        dist[i] = cities[i].c; // Initial state: build in each city

    vector<int> parent(n, -1); // check from where electricity comes from i.e. parent[i] = j means electricity in i comes from j

    vector<bool> done(n); // mark cities whose power decision is final

    // Prim's algorithm
    long long total_cost = 0;
    for (int step = 0; step < n; step++)
    {
        int v = -1;
        for (int i = 0; i < n; i++)
            if (!done[i] && (v == -1 || dist[i] < dist[v]))
                v = i; // Find the least distance undone vertex -> This city's power plan is final now

        done[v] = true;
        total_cost += dist[v];

        // Now since v is powered we check for other undone vertices, if v can help them to power up in better way than their current state
        for (int u = 0; u < n; u++)
            if (!done[u])
            {
                long long wire_cost = (cities[v].k + cities[u].k) * (abs(cities[v].x - cities[u].x) + abs(cities[v].y - cities[u].y));
                if (wire_cost < dist[u])
                    dist[u] = wire_cost, parent[u] = v;
            }
    }

    // Translate computations done to result
    vector<int> stations;         // Stations in which cities
    vector<pair<int, int>> wires; // Connections listed in for of (u, v) representing u to v

    for (int i = 0; i < n; i++)
    {
        if (parent[i] == -1)
            stations.emplace_back(i + 1);
        else
            wires.emplace_back(i + 1, parent[i] + 1);
    }

    // Output
    cout << total_cost << '\n';
    size_t len_stations = stations.size();
    cout << len_stations << '\n';

    for (size_t i = 0; i < len_stations; i++)
        cout << stations[i] << (i == len_stations - 1 ? '\n' : ' ');

    cout << wires.size() << '\n';
    for (auto [a, b] : wires)
        cout << a << ' ' << b << '\n';

    return 0;
}
