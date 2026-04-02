#include <bits/stdc++.h>
using namespace std;

// IMP: EVEN WHILE IMPLEMENTING ON UNDIRECETED GRAPH WE CAN USE SAME TEMPLATE AS THE parent ARRAY IS JUST FOR THE DATA STRUCTURE IMPLICIT NOT RELEVANT TO GRAPH

#define optimal_DSU

#ifdef naive_DSU

class DSU
{
private:
    vector<int> parent;

public:
    // Constructor
    DSU(int n = 0) { init(n); }

    // make
    void init(int n)
    {
        parent.resize(n);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    // find
    int find(int x)
    {
        while (parent[x] != x)
            x = parent[x];
        return x;
    }

    // union
    void unite(int a, int b)
    {
        a = find(a), b = find(b);
        if (a == b)
            return;
        parent[b] = a;
    }

    // Check if a and b belong to same group
    bool same(int a, int b) { return find(a) == find(b); }
};

#endif

#ifdef optimal_DSU

class DSU
{
private:
    vector<int> parent, sz;

public:
    // Constructor
    DSU(int n = 0) { init(n); }

    // Make
    void init(int n)
    {
        parent.resize(n);
        sz.assign(n, 1);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    // Find
    int find_recursive(int x)
    {
        if (parent[x] == x)
            return x;
        return parent[x] = find_recursive(parent[x]);
    }
    int find_iterative(int x)
    {
        int root = x;
        while (parent[root] != root)
            root = parent[root];
        
        // path compression
        while (parent[x] != x)
        {
            int p = parent[x];
            parent[x] = root;
            x = p;
        }
        return root;
    }

    // Union
    void unite(int a, int b)
    {
        a = find_iterative(a), b = find_iterative(b);
        if (a == b)
            return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    // Check if a, b in same group
    bool same(int a, int b) { return find_iterative(a) == find_iterative(b); }
};

#endif
