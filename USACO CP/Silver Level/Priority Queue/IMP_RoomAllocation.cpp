#include <bits/stdc++.h>
using namespace std;

constexpr int N_MAX = 2e5;
pair<pair<int, int>, int> customers[N_MAX]; // arrival and departure day
int room_allocated[N_MAX];

int main()
{
    // Make I/O faster
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Take input
    vector<pair<int, int>> buffer;
    buffer.reserve(N_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> rooms(greater<pair<int, int>>(), move(buffer));
    int n; // no. of customers
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> customers[i].first.first >> customers[i].first.second;
        customers[i].second = i;
    }

    // Process
    sort(customers, customers + n);
    int last_room = 0;
    for (int i = 0; i < n; i++)
    {
        const auto &elt = customers[i];
        if (rooms.empty() || rooms.top().first >= elt.first.first)
        {
            last_room++;
            rooms.push({elt.first.second, last_room});
            room_allocated[elt.second] = last_room;
        }
        else
        {
            auto popping = rooms.top();
            rooms.pop();
            rooms.emplace(elt.first.second, popping.second);
            room_allocated[elt.second] = popping.second;
        }
    }

    cout << last_room << '\n';
    for (int i = 0; i < n - 1; i++)
        cout << room_allocated[i] << ' ';
    cout << room_allocated[n - 1] << '\n';
}
