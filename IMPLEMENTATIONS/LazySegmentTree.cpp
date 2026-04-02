#include <bits/stdc++.h>
using namespace std;

/*
PRIVATE MEMBER VARIABLES:
    1. Default
    2. SegTree
    3. LazyUpdateTree
    4. Length of original array

PRIVATE MEMBER FUNCTIONS:
    1. Combine
    2. Resolve
    3. Range update recursive
    4. Range query recursive
    5. Build function

PUBLIC MEMBER FUNCTIONS:
    1. Constructor with len and vector
    2. Public range update
    3. Public range query
*/

template <typename T>
class LazySegTree
{
private:
const T DEFAULT = T();

    int len;
    vector<T> tree, lazy;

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

        if (ql > r || qr < l)
            return;

        if (ql <= l && qr >= r)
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

        if (ql > r || qr < l)
            return DEFAULT;

        if (r <= qr && l >= ql)
            return tree[v];

        int mid = (l + r) >> 1;

        return combine(query(v << 1, l, mid, ql, qr), query(v << 1 | 1, mid + 1, r, ql, qr));
    }

public:
    LazySegTree(const vector<T> &arr) : len(arr.size()), tree(len << 2), lazy(len << 2) { build(1, 0, len - 1, arr); }

    void update(int l, int r, T val) { return update(1, 0, len - 1, l, r, val); }

    T query(int l, int r) { return query(1, 0, len - 1, l, r); }
};
