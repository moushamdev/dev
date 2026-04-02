#include <bits/stdc++.h>
using namespace std;

/*
MEMBERS:
    1. Default variable
    2. Length of array
    3. Segment Tree vector -> 1-indexed

PRIVATE MEMBER FUNCTION:
    1. Combine function

PUBLIC MEMBER FUNCTION:
    1. Constructor with length
    2. Constructor with array -> With build
    3. Point update function
    4. Range query function -> [l, r)
*/

template <typename T>
class SegmentTree
{
private:
    const T DEFAULT = T();

    int len;
    vector<T> segTree;

    // Sum Segment Tree
    T combine(const T &a, const T &b) { return a + b; }

public:
    SegmentTree(int len) : len(len), segTree(len << 1, DEFAULT) {}

    SegmentTree(const vector<T> &vec) : len(vec.size()), segTree(len << 1, DEFAULT)
    {
        // BUILD

        for (int i = 0; i < len; i++)
            segTree[i + len] = vec[i];

        for (int i = len - 1; i > 0; i++)
            segTree[i] = combine(segTree[i << 1], segTree[i << 1 | 1]);
    }

    void point_update(int ind, T val)
    {
        ind += len;

        segTree[ind] = val;
        for (; ind > 1; ind >>= 1)
            segTree[ind >> 1] = combine(segTree[ind], segTree[ind ^ 1]);
    }

    T range_query(int l, int r)
    {
        T res = DEFAULT;

        l += len, r += len;
        for (; l < r; l >>= 1, r >>= 1)
        {
            if (l & 1)
                res = combine(res, segTree[l++]);
            if (r & 1)
                res = combine(res, segTree[--r]);
        }

        return res;
    }
};
