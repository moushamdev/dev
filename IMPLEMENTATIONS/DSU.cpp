#include <bits/stdc++.h>
using namespace std;

/*
PRIVATE MEMBER VARIABLES:
    1. parent
    2. size
*/

class DSU
{
private:
    vector<int> pr, sz;

public:
    DSU(int n) : pr(n), sz(n, 1) { iota(pr.begin(), pr.end(), 0); }

    int find(int a)
    {
        while (pr[a] != a)
        {
            pr[a] = pr[pr[a]];
            a = pr[a];
        }

        return a;
    }

    bool unite(int a, int b)
    {
        a = find(a);
        b = find(b);

        if (a == b)
            return false;

        if (sz[a] > sz[b])
            swap(a, b);

        pr[a] = b;
        sz[b] += sz[a];

        return true;
    }

    bool same_set(int a, int b) { return find(a) == find(b); }
};
