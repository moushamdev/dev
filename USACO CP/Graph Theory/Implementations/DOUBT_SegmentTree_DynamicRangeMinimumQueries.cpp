// Problem Link: https://cses.fi/problemset/task/1649

#include <bits/stdc++.h>
using namespace std;

#define solution_iterative

#ifdef solution_recursive

/*
SEGMENT TREE: Stores information about array ranges in a binary tree form

Normal array:
    Update -> O(1)
    Query -> O(N)
Segment Tree:
    Update -> O(log N)
    Query -> O(log N)

Supports:
    1. Point update -> Chnage value at index
    2. Range query -> [l, r] => In this question range min. query

Tree representation:
    1. Stored in array "segtree"
    2. Root at index 1
    3. Left child = 2 * node
    4. Right child = 2 * node + 1
*/

// IMP: SEGMENT TREE NEVER STORES THE ORIGINAL ARRAY JUST THE SEGMENT TREE

/*
SEGMENT TREE CLASS:
    1. Its own storage (tree array)
    2. Build logic
    3. Update logic
    4. Query logic
    5. Size tracking

TEMPLATE USED: Allows segment tree to work with any datatype - int, long long, double, custom struct
*/

template <class T>
class MinSegmentTree
{
private:
    /*
    DEFAULT VALUE = A very big number -> While searching min in range [L, R] we may encounter  a range [A, B] where A > R so we need to return something which doesn't affect the ans, i.e.
                    min(real_value, DEFAULT_VALUE) = real_value
    */
    const T DEFAULT = numeric_limits<T>::max();

    // length of original array
    int len;

    /*
    SegTree array stores tree nodes
    Each index in the vector represents: min. value in some range

    We do not use 0-indexed for simpler child formulae: left child = 2 * node, right child = 2 * node + 1
    Original input is 0-indexed but we convert it to 1-indexed in segTree
    */
    vector<T> segTree;

    /*
    Whenever a node has two children, this function tells how to combine their ans
    Since we want min. query,
        ans = min(left_ans, right_ans)
    *If solving sum -> This would be addition*
    */
    T combine(const T &a, const T &b) { return min(a, b); }

    /*
    Construct segment tree from input array

    Parameters:
        arr -> Original array
        at -> current node index on the tree
        at_left -> left boundary range this node represents
        at_right -> right boundary of range this node represents

     Each node stores:
        min. value of arr[at_left ... at_right]
    */
    void build(const vector<T> &arr, int at, int at_left, int at_right)
    {
        // Base case: Leaf node
        if (at_left == at_right)
        {
            segTree[at] = arr[at_left];
            return;
        }

        // Split current range into 2 halves
        int mid = (at_left + at_right) >> 1;

        build(arr, at << 1, at_left, mid);
        build(arr, at << 1 | 1, mid + 1, at_right); // NOTE: If x is even then x | 1 is x + 1

        segTree[at] = combine(segTree[at << 1], segTree[at << 1 | 1]);
    }

    /*
    Change value at one index in the array

    ind -> index to update
    val -> new value

    We go down the tree until we reach leaf node representing that index
    Then while returning back, we recompute parents

    Changes the segment tree according to point change in the original array
    */
    void set(int ind, T val, int at, int at_left, int at_right)
    {
        if (at_left == at_right)
        {
            segTree[at] = val;
            return;
        }

        int mid = (at_left + at_right) >> 1;

        // For any parent, if we wanna go to the children, it will either go to the left or right child depending on value of ind
        if (ind <= mid)
            set(ind, val, at << 1, at_left, mid);
        else
            set(ind, val, at << 1 | 1, mid + 1, at_right);

        segTree[at] = combine(segTree[at << 1], segTree[at << 1 | 1]);
    }

    /*
    Return min. value in range [start, end]

    Three situations may occur:
        1. No overlap: Current node range is completely outisde query -> ignore it -> return DEFAULT
        2. Complete overlap: Current node range is fully inside query -> return stored value directly
        3. Partial overlap: Part of range is useful -> go deeper into children

    Parameters:
        1. start: query range left boundary
        2. end: query range right boundary
        3. at: current node number in segment tree array
        4. at_left: left boundary of array range this node covers
        5. at_right: right boundary of array range this node covers
    */
    T range_min(int start, int end, int at, int at_left, int at_right)
    {
        // No overlap
        if (at_right < start || end < at_left)
            return DEFAULT;

        // Complete overlap => [at_left, at_right] is inside [start, end]
        if (start <= at_left && at_right <= end)
            return segTree[at];

        // Partial overlap
        int mid = (at_left + at_right) >> 1;

        T left_res = range_min(start, end, at << 1, at_left, mid);
        T right_res = range_min(start, end, at << 1 | 1, mid + 1, at_right);

        return combine(left_res, right_res);
    }

public:
    /*
    Constructor when user only gives size.
    Tree created but not built yet
    */
    MinSegmentTree(int len) : len(len)
    {
        segTree = vector<T>(len << 2, DEFAULT);
    }

    /*
    Constructor when user gives full array.
    Automatically builds tree
    */
    MinSegmentTree(const vector<T> &arr) : len(arr.size())
    {
        segTree = vector<T>(len << 2, DEFAULT);
        build(arr, 1, 0, len - 1);
    }

    /*
    Public update function
    User only gives index and value.
    Internal recursion handled automatically
    */
    void Valset(int ind, T value)
    {
        set(ind, value, 1, 0, len - 1);
    }

    /*
    Public query function
    User only gives range
    */
    T range_min(int start, int end)
    {
        return range_min(start, end, 1, 0, len - 1);
    }
};

#define UPDATE 1

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> arr(n);

    for (long long &i : arr)
        cin >> i;

    MinSegmentTree<long long> segTree(arr);

    while (q--)
    {
        int type;
        cin >> type;

        if (type == UPDATE)
        {
            int ind, val;
            cin >> ind >> val;

            segTree.Valset(ind - 1, val);
        }
        else
        {
            int start, end;
            cin >> start >> end;

            cout << segTree.range_min(start - 1, end - 1) << '\n';
        }
    }

    return 0;
}

#endif

#ifdef solution_iterative

/*
SEGMENT TREE: Stores information abt array ranges in a binary tree form

Normal array:
    Update -> O(1)
    Query -> O(N)

Segment Tree
    Update -> O(log N)
    Query -> O(log N)

Supports:
    1. Point update
    2. Range minimum query

Iterative version idea: Instead of building tree using recursion, we store the tree inside ONE array in special layout

Tree layout:
    Indices:
        [len ... 2*len-1] -> leaves (original array values)
        [1 ... len-1] -> internal nodes

Segment Tree Class:
    1. Storage array
    2. Update logic
    3. Query logic
    4. Size tracking

Template Used: Allows tree to work with any datatype
*/

template <class T>
class MinSegmentTree
{
private:
    /*
    DEFAULT = Large value used when segment doesn't contribute to query
    e.g. min(real_value, DEAFAULT) = real_value
    */
    const T DEFAULT = numeric_limits<T>::max();

    /*
    segTree layout:
        [len ... 2*len-1] -> leaves (original array)
        [1 ... len-1] -> internal nodes
    */
    vector<T> segTree;

    // length of orignal array
    int len;

public:
    /*
    Constructor:
        Creates empty segment tree
        Initially all leaves contain DEFAULT value
    */
    MinSegmentTree(int len) : len(len), segTree(len << 1, DEFAULT) {}

    // Constructor with vector -> FAST BUILD
    MinSegmentTree(const vector<T> &arr)
    {
        len = arr.size();
        segTree.assign(len << 1, DEFAULT);

        // Original array (base level)
        for (int i = 0; i < len; i++) // We take i = 0 then add len everytime
            segTree[len + i] = arr[i];

        // Now construct the other levels strating
        for (int i = len - 1; i > 0; i--) // Not >= 0 as segment tree we make is 1-indexed
            segTree[i] = min(segTree[i << 1], segTree[i << 1 | 1]);
    }

    void set(int ind, T val)
    {
        // Move to leaf position and update it
        ind += len;
        segTree[ind] = val;

        /*
        Now update parent nodes,
            parent = ind / 2
        but for updating we need min. of node and sibling,
        and sibling is given by,
            sibling = ind ^ 1
            which is same in one operation as doing: sibling = (ind % 2 == 0 ? ind + 1 : ind - 1)
        */
        for (; ind > 1; ind >>= 1)
            segTree[ind >> 1] = min(segTree[ind], segTree[ind ^ 1]);
    }

    /*
    RANGE MIN QUERY:
        Query range: [start, end)
    Start inclusive, end exclusive simplifies movement interval
    */
    T range_min(int start, int end)
    {
        T ans = DEFAULT;

        // INTUITION NEEDED FULLY -> DOUBT
        for (start += len, end += len; start < end; start >>= 1, end >>= 1)
        // Initialization: Move start and end to leaf level -> start, end += len
        // Increment: Move upward until ranges merge
        {
            if (start & 1)
                ans = min(ans, segTree[start++]);
            if (end & 1)
                ans = min(ans, segTree[--end]);
        }

        return ans;
    }
};

#define UPDATE 1

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> vec(n);
    for (int i = 0; i < n; i++)
        cin >> vec[i];

        MinSegmentTree<long long> segTree(vec);

    while (q--)
    {
        int type;
        cin >> type;

        if (type == UPDATE)
        {
            int ind, val;
            cin >> ind >> val;

            segTree.set(ind - 1, val);
        }
        else
        {
            int l, r;
            cin >> l >> r;

            // Convert to half-open interval: [l-1, r)
            cout << segTree.range_min(l - 1, r) << '\n';
        }
    }

    return 0;
}

#endif
