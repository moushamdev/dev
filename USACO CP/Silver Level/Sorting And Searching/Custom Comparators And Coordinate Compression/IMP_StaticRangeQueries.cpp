// Problem Link: https://codeforces.com/gym/102951/problem/D

#include <bits/stdc++.h>
using namespace std;

constexpr int DEFENSIVE_SIZE = 5;

// Primary data structures
constexpr int INPUT_MAX = 1e5;
pair<pair<int, int>, int> updates[INPUT_MAX + DEFENSIVE_SIZE]; // 0-indexed
pair<int, int> queries[INPUT_MAX + DEFENSIVE_SIZE];            // 0-indexed
vector<int> indices;                                           // 0-indexed -> special indices (involved in input)

// Data structures for prefix sum
constexpr int UNIQUE_INPUT_MAX = 4e5;
long long difference_arr[UNIQUE_INPUT_MAX + DEFENSIVE_SIZE];  // 1-indexed
int width[UNIQUE_INPUT_MAX + DEFENSIVE_SIZE];                 // 1-indexed
long long interval_values[UNIQUE_INPUT_MAX + DEFENSIVE_SIZE]; // 1-indexed
long long totalPrefixSum[UNIQUE_INPUT_MAX + DEFENSIVE_SIZE];  // 1-indexed

int get_index(int elt)
{
    return lower_bound(indices.begin(), indices.end(), elt) - indices.begin();
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q; // no. of updates, no. of queries
    cin >> N >> Q;
    for (int i = 0; i < N; i++)
    {
        int l, r, v;
        cin >> l >> r >> v;
        updates[i] = {{l, r}, v};
        indices.insert(indices.end(), {l, r});
    }
    for (int i = 0; i < Q; i++)
    {
        int l, r;
        cin >> l >> r;
        queries[i] = {l, r};
        indices.insert(indices.end(), {l, r});
    }

    sort(indices.begin(), indices.end());
    indices.erase(unique(indices.begin(), indices.end()), indices.end());

    for (int i = 0; i < N; i++)
    {
        difference_arr[get_index(updates[i].first.first) + 1] += updates[i].second;
        difference_arr[get_index(updates[i].first.second) + 1] -= updates[i].second;
    }

    for (size_t i = 0; i < indices.size() - 1; i++)
        width[i + 1] = indices[i + 1] - indices[i];

    for (size_t i = 1; i < indices.size(); i++)
        interval_values[i] = interval_values[i - 1] + difference_arr[i];

    for (size_t i = 1; i < indices.size(); i++)
        totalPrefixSum[i] = totalPrefixSum[i - 1] + width[i] * interval_values[i];

    for (int i = 0; i < Q; i++)
        cout << totalPrefixSum[get_index(queries[i].second)] - totalPrefixSum[get_index(queries[i].first)] << '\n';

    return 0;
}

/*
1. By pre-splitting (including the queried points in the special indices too and not just the updates ones), we turn every query boundary into a natural cut point, avoiding special-case arithmetic later.
2. To get where to use 1 to <= n and where 1 to < n or so try to visualize where we are ultimately using the array in output and what may we index at and that any interval is ofc 1 less than total nodes
*/