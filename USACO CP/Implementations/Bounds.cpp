#include <bits/stdc++.h>
using namespace std;

// IMP: BE CAREFUL ABOUT USING LVALUE REFERENCE
int lower_bound(const vector<int> &arr, int lo, int hi, int x)
{
    // Invariant before loop:
    // 1) For all i < lo, arr[i] < x
    // 2) For all i >= hi, arr[i] >= x
    // Search space is [lo, hi)

    while (lo < hi)
    {
        // mid is always in [lo, hi)
        int mid = lo + ((hi - lo) >> 1);

        if (arr[mid] >= x)
        {
            // arr[mid] can be an answer
            // so shrink right boundary
            // invariant preserved:
            // mid becomes part of [hi, end)
            hi = mid;
        }
        else
        {
            // arr[mid] < x → cannot be answer
            // discard left including mid
            // invariant preserved:
            // all i < lo remain < x
            lo = mid + 1;
        }
    }

    // lo == hi
    // lo is the first index where arr[lo] >= x
    // if lo == arr.size(), no such element exists
    return lo;
}

int upper_bound(const vector<int> &arr, int lo, int hi, int x)
{
    // Invariant before loop:
    // 1) For all i < lo, arr[i] <= x
    // 2) For all i >= hi, arr[i] > x
    // Search space is [lo, hi)

    while (lo < hi)
    {
        int mid = lo + ((hi - lo) >> 1);

        if (arr[mid] <= x)
        {
            // arr[mid] cannot be answer
            // discard left including mid
            // invariant preserved
            lo = mid + 1;
        }
        else
        {
            // arr[mid] > x → candidate
            // shrink right boundary
            // invariant preserved
            hi = mid;
        }
    }

    // lo == hi
    // lo is the first index where arr[lo] > x
    return lo;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int size, element;
    cin >> size >> element;
    vector<int> arr(size);
    for (int &elt : arr)
        cin >> elt;

    sort(arr.begin(), arr.end());

    int lb = lower_bound(arr, 0, size, element);
    int ub = upper_bound(arr, 0, size, element);

    // IMP: TERNARY OPERATOR NEEDS BOTH ITS RESULTS (ON EITHER SIDE OF :) TO BE OF SAME DATATYPE

    cout << "Lower Bound: ";
    if (lb == size)
        cout << "NOT FOUND!";
    else
        cout << lb;
    cout << '\n';

    cout << "Upper Bound: ";
    if (ub == size)
        cout << "NOT FOUND!";
    else
        cout << ub;
    cout << '\n';

    return 0;
}
