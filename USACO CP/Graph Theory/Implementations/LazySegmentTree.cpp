#include <bits/stdc++.h>
using namespace std;

// KEY INVARIANT: tree[v] is always correct for its segment (for any v we check), even if its children are wrong

#define solution_recursive

#ifdef solution_recursive

template <typename T>
class LazySegTree
{
private:
    const T DEFAULT = 0;
    int len;

    vector<T> tree;
    vector<T> lazy; // every suppose node v represents segment [l, r] then lazy[v] = k means all elements in [l, r] needs to be incremented by 5

    T combine(const T &a, const T &b) { return a + b; }

    void build(int v, int l, int r, const vector<T> &arr)
    {
        if (l == r)
        {
            tree[v] = arr[l];
            return;
        }

        int mid = (l + r) >> 1;

        build(v << 1, l, mid, arr);
        build(v << 1 | 1, mid + 1, r, arr);

        tree[v] = combine(tree[v << 1], tree[v << 1 | 1]);
    }

    void resolve(int v, int l, int r)
    {
        if (lazy[v] != 0)
        {
            tree[v] += lazy[v] * (r - l + 1);

            if (l != r)
            {
                lazy[v << 1] += lazy[v];
                lazy[v << 1 | 1] += lazy[v];
            }

            lazy[v] = 0;
        }
    }

    void update(int v, int l, int r, int ql, int qr, T val)
    {
        resolve(v, l, r);

        if (qr < l || ql > r)
            return;

        if (ql <= l && r <= qr)
        {
            lazy[v] += val;

            resolve(v, l, r);
            return;
        }

        int mid = (l + r) >> 1;

        update(v << 1, l, mid, ql, qr, val);
        update(v << 1 | 1, mid + 1, r, ql, qr, val);

        tree[v] = combine(tree[v << 1], tree[v << 1 | 1]);
    }

    T query(int v, int l, int r, int ql, int qr)
    {
        resolve(v, l, r);

        if (qr < l || ql > r)
            return DEFAULT;

        if (ql <= l && r <= qr)
            return tree[v];

        int mid = (l + r) >> 1;

        return combine(query(v << 1, l, mid, ql, qr), query(v << 1 | 1, mid + 1, r, ql, qr));
    }

public:
    // Constructor
    LazySegTree(const vector<T> &arr) : len(arr.size()), tree(len << 2), lazy(len << 2) { build(1, 0, len - 1, arr); }

    void update(int l, int r, T val) { range_update(1, 0, len - 1, l, r, val); }

    T query(int l, int r) { return range_query(1, 0, len - 1, l, r); }
};

#endif
