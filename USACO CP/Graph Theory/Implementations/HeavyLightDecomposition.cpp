#include <bits/stdc++.h>
using namespace std;

template <typename T>
class SegmentTree
{
private:
    int len;
    vector<int> tree;

    const T DEFAULT = T();

    T combine(const T &a, const T &b) { return a + b; }

public:
    SegmentTree(int n) : len(n), tree(n, DEFAULT) {}

    SegmentTree(const vector<int> &arr) : len(arr.size()), tree(arr.size(), DEFAULT)
    {
        for (int i = 0; i < len; i++)
            tree[i + len] = arr[i];

        for (int i = len - 1; i > 0; i--)
            tree[i] = combine(tree[i << 1], tree[i << 1 | 1]);
    }

    void update(int ind, T val)
    {
        ind += len;
        tree[ind] = val;

        for (; ind > 1; ind >>= 1)
            tree[ind >> 1] = combine(tree[ind], tree[ind ^ 1]);
    }

    T query(int l, int r) // [l, r)
    {
        T res = DEFAULT;

        for (l += len, r += len; l < r; l <<= 1, r <<= 1)
        {
            if (l & 1)
                res = combine(res, tree[l++]);
            if (r & 1)
                res = combine(res, tree[--r]);
        }

        return res;
    }
};

template <typename T>
class HLD
{
private:
    const T DEFAULT = T();

    int n;                   // no. of nodes
    vector<vector<int>> adj; // adjacency list

    vector<int> par;     // par[v] = parent of nod ev
    vector<int> depth;   // depth[v] = depth of node v from root
    vector<int> heavy;   // heavy[v] = heavy child of node v
    vector<int> head;    // head[v] = head of chain which contains node v
    vector<int> pos;     // pos[v] = position of v in base array -> base array is an ordinary vector where we store tree nodes in the order HLD assigns them
    vector<int> subtree; // subtree[v] = subtree size of v

    int timer; // current index in base array

    SegmentTree<T> seg;

    /*
    dfs(v, p) calculates:
        - subtree size
        - heavy child
        - parent
        - depth
    */
    int dfs(int v, int p)
    {
        parent[v] = p;
        subtree[v] = 1;

        int maxSize = 0;

        for (int u : adj[v])
            if (u != p)
            {
                depth[u] = depth[v] + 1;
                int childSize = dfs(u, v);

                subtree[v] += childSize;

                // choose largest subtree child as heavy
                if (childSize > maxSize)
                {
                    maxSize = childSize;
                    heavy[v] = u;
                }
            }

        return subtree[v];
    }

    /*
    decompose(v, h) assigns
        - chain head
        - position in base array
    */
    void decompose(int v, int h)
    {
        head[v] = h;
        pos[v] = timer++;

        // continue same chain for heavy child
        if (heavy[v] != -1) // In correct HLD heavy[v] == -1 means v is leaf (ofc after dfs, not at beginning)
            decompose(heavy[v], h);

        for (int u : adj[v])

            if (u != parent[v] && u != heavy[v])
                decompose(u, u);
    }

public:
    HLD(vector<vecor<int>> &graph) : n(nodes), adj(graph), parent(n), depth(n), heavy(n, -1), head(n), pos(n), subtree(n), timer(0), seg(n)
    {
        dfs(0, -1); // assume root = 0
        decompose(0, 0);
    }

    void update_node(int v, T val) { seg.update(pos[v], val); }

    T query_subtee(int v) { return seg.query(pos[v], pos[v] + subtree[v]); }

    T query_path(int a, int b)
    {
        T result = DEFAULT;

        while (head[a] != head[b]) // while a and b are not in the same chain
        {
            if (depth[head[a] < depth[head[b]]])
                swap(a, b); // make sure a is on the deeper chain

            result += seg.query(pos[head[a]], pos[a] + 1);

            a = parent[head[a]];
        }

        // Now both nodes are at the same chain
        if (depth[a] > depth[b])
            swap(a, b); // a above b in the tree

        result += seg.query(pos[a], pos[b] + 1);

        return result;
    }
};
