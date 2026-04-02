// Problem Link: https://cses.fi/problemset/task/1137

#include <bits/stdc++.h>
using namespace std;

template <class T>
class BIT
{
private:
    int len;
    vector<T> bit, arr; // bit is 1-indexed, arr is 0-indexed

public:
    BIT(int sz) : len(sz), bit(sz + 1), arr(sz) {}

    void add(int ind, T val)
    {
        arr[ind] += val;
        ind++;

        for (; ind <= len; ind += ind & -ind)
            bit[ind] += val;
    }

    void set(int ind, T val) { add(ind, val - arr[ind]); }

    T pref_sum(int ind)
    {
        ind++;
        T total = 0;
        for (; ind > 0; ind -= ind & -ind)
            total += bit[ind];

        return total;
    }
};

vector<vector<int>> adj;
vector<int> start, ending;

int timer = 0;

void euler_tour(int at, int prev)
{
    start[at] = timer++;
    for (int v : adj[at])
        if (v != prev)
            euler_tour(v, at);

    ending[at] = timer;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> vals(n);
    for (int &v : vals)
        cin >> v;

    adj.resize(n);
    for (int e = 1; e < n; e++)
    {
        int v1, v2;
        cin >> v1 >> v2;

        adj[--v1].emplace_back(--v2);
        adj[v2].emplace_back(v1);
    }

    start.resize(n);
    ending.resize(n);
    euler_tour(0, -1);

    BIT<long long> fenwick(n);
    for (int i = 0; i < n; i++)
        fenwick.set(start[i], vals[i]);

    while (q--)
    {
        int type;
        cin >> type;

        if (type == 1)
        {
            int node, val;
            cin >> node >> val;
            fenwick.set(start[--node], val);
        }
        else
        {
            int node;
            cin >> node;

            long long end_sum = fenwick.pref_sum(ending[--node] - 1);
            long long start_sum;
            if (start[node] == 0)
                start_sum = 0;
            else
                start_sum = fenwick.pref_sum(start[node] - 1);

            cout << end_sum - start_sum << '\n';
        }
    }

    return 0;
}
