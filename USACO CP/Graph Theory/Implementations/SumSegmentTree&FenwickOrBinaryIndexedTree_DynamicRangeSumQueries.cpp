// Problem Link: https://cses.fi/problemset/task/1648

#include <bits/stdc++.h>
using namespace std;

#define UPDATE 1

#define solution_fenwickORbinaryIndexedTree

#ifdef solution_recursive

template <class T>
class SumSegmentTree
{
private:
    const T DEFAULT = 0;

    int len;
    vector<T> segTree;

    T combine(const T &a, const T &b) { return a + b; }

    void build(const vector<T> &arr, int at, int at_left, int at_right)
    {
        if (at_left == at_right)
        {
            segTree[at] = arr[at_left];
            return;
        }

        int mid = (at_left + at_right) >> 1;

        build(arr, at << 1, at_left, mid);
        build(arr, at << 1 | 1, mid + 1, at_right);

        segTree[at] = combine(segTree[at << 1], segTree[at << 1 | 1]);
    }

    void set(int ind, T val, int at, int at_left, int at_right)
    {
        if (at_left == at_right)
        {
            segTree[at] = val;
            return;
        }

        int mid = (at_left + at_right) >> 1;

        if (ind <= mid)
            set(ind, val, at << 1, at_left, mid);
        else
            set(ind, val, at << 1 | 1, mid + 1, at_right);

        segTree[at] = combine(segTree[at << 1], segTree[at << 1 | 1]);
    }

    T range_sum(int start, int end, int at, int at_left, int at_right)
    {
        if (at_right < start || end < at_left)
            return DEFAULT;

        if (start <= at_left && at_right <= end)
            return segTree[at];

        int mid = (at_left + at_right) >> 1;
        T left_res = range_sum(start, end, at << 1, at_left, mid);
        T right_res = range_sum(start, end, at << 1 | 1, mid + 1, at_right);
        return combine(left_res, right_res);
    }

public:
    SumSegmentTree(int len) : len(len)
    {
        segTree = vector<T>(len << 2, DEFAULT);
    }

    SumSegmentTree(const vector<T> &arr) : len(arr.size())
    {
        segTree = vector<T>(len << 2, DEFAULT);
        build(arr, 1, 0, len - 1);
    }

    void Val_set(int ind, T value)
    {
        set(ind, value, 1, 0, len - 1);
    }

    T Val_range_sum(int start, int end)
    {
        return range_sum(start, end, 1, 0, len - 1);
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> arr(n);
    for (long long &i : arr)
        cin >> i;

    SumSegmentTree<long long> segTree(arr);

    while (q--)
    {
        int type;
        cin >> type;

        if (type == UPDATE)
        {
            int ind, val;
            cin >> ind >> val;

            segTree.Val_set(ind - 1, val);
        }
        else
        {
            int start, end;
            cin >> start >> end;

            cout << segTree.Val_range_sum(start - 1, end - 1) << '\n';
        }
    }

    return 0;
}

#endif

#ifdef solution_iterative

template <class T>
class SumSegmentTree
{
private:
    const T DEFAULT = 0;

    int len;
    vector<T> segTree;

    T combine(const T &a, const T &b) { return a + b; }

public:
    SumSegmentTree(int len) : len(len), segTree(len << 1, DEFAULT) {}

    SumSegmentTree(const vector<T> &vec)
    {
        len = vec.size();
        segTree.resize(len << 1, DEFAULT);

        for (int i = 0; i < len; i++)
            segTree[i + len] = vec[i];

        for (int i = len - 1; i > 0; i--)
            segTree[i] = combine(segTree[i << 1], segTree[i << 1 | 1]);
    }

    void set(int ind, T val)
    {
        ind += len;
        segTree[ind] = val;
        for (; ind > 1; ind >>= 1)
            segTree[ind >> 1] = combine(segTree[ind], segTree[ind ^ 1]);
    }

    T range_sum(int start, int end)
    {
        T sum = DEFAULT;
        for (start += len, end += len; start < end; start >>= 1, end >>= 1)
        {
            if (start & 1)
                sum = combine(sum, segTree[start++]);
            if (end & 1)
                sum = combine(sum, segTree[--end]);
        }
        return sum;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    SumSegmentTree<long long> segTree(n);
    for (int i = 0; i < n; i++)
    {
        int k;
        cin >> k;
        segTree.set(i, k);
    }

    for (int i = 0; i < q; i++)
    {
        int type, arg1, arg2;
        cin >> type >> arg1 >> arg2;
        if (type == UPDATE)
            segTree.set(arg1 - 1, arg2);
        else
            cout << segTree.range_sum(arg1 - 1, arg2) << '\n';
    }

    return 0;
}

#endif

#ifdef solution_fenwickORbinaryIndexedTree

/*
BINARY INDEXED TREE (FENWICK TREE)

Purpose:
    Efficiently supports:
        1. Point update
        2. Prefix sum query
    From these we can compute range sum queries

Time complexity:
    Point update -> O(log N)
    Prefix sum -> O(log N)
    Range Sum -> O(log N)

Key idea: Each index in the BIT stores the sum of a specific range, determined by the lowest set bit (LSB) of the index
*/

template <class T>
class BIT // BIT -> Binary Indexed Tree
{
private:
    /*
    size: number of elements in the original array
    bit: internal fenwick tree array (1-indexed) where bit[i] stores sum of a partial range ending at i
    arr: stores the original array values needed so that set() can compute the difference between new and old values
    */
    int size;
    vector<T> bit, arr;
    // INVARIANT: bit[i] = sum of arr[i - lowbit(i) + 1 ... i]

    // Reason of needing difference: The fenwick tree doesn't store the values but just partial sum over a range, so lets say we set index i from a to b then we have change = b - a which we can simply add to all range sums containing index i so difference needs to be computedm the pure value has no use

public:
    // Constructor: initializes BIT of given size
    BIT(int sz) : size(sz), bit(sz + 1), arr(sz) {}

    /*
    Adds `val` to element at index `ind`

    Steps:
        1. Update original array
        2. Move to fenwick tree indexing (ind++ => 1-indexed)
        3. While inside tree bounds:
              Update current BIT node
              Jump to next responsible node using ind += ind & -ind
    */
    void add(int ind, T val)
    {
        arr[ind] += val;
        ind++; // Convert from 0 to 1-indexed

        /*
        IMP: By two's complement, -i = (~i) + 1
             e.g., +1 = 0001, -1 = 1110 + 1 = 1111
        In -i, all bits below the lowest 1 flipped to 0, lowest 1 stays aligned, all higher bits flipped => ALWAYS TRUE
        So & them gives just the lowest set bit
        */
       // We must update every bit[x] such that x - lowbit(x) < ind <= x where ind is fenwixk index of the updated element
       // Adding lowbit till it is inside size
        for (; ind <= size; ind += ind & -ind)
            bit[ind] += val;
    }

    // Sets the value at index `ind` to `val`
    void set(int ind, T val)
    {
        add(ind, val - arr[ind]);
    }

    /*
    Returns the prefix sum of range [0, ind]

    Logic:
        Start from ind+1 in BIT
        Repeatedly:
            Add current BIT value
            Move to parent using ind -= ind & -ind
    */
    T pref_sum(int ind)
    {
        ind++; // Convert to 1-indexed
        T total = 0;

        /*
        e.g. we have i = 7
             bit[7] covers arr[6]
             bit[6] covers arr[4 ... 5]
             bit[4] covers arr[0 ... 3] -(NOTE: > [1 ... 4] in fenwick)
            so we do -= lowbit to go to next
        */
        for (; ind > 0; ind -= ind & -ind)
            total += bit[ind];

        return total;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    BIT<long long> bit(n);
    for (int i = 0; i < n; i++)
    {
        int n;
        cin >> n;
        bit.set(i, n);
    }

    while (q--)
    {
        int type, arg1, arg2;
        cin >> type >> arg1 >> arg2;

        if (type == UPDATE)
            bit.set(arg1 - 1, arg2);
        else
            cout << bit.pref_sum(arg2 - 1) - bit.pref_sum(arg1 - 2) << '\n';
    }

    return 0;
}

#endif
