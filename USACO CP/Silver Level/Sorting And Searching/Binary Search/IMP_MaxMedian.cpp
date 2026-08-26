// PROBLEM LINK: https://codeforces.com/contest/1201/problem/C

#include <bits/stdc++.h>
using namespace std;

template <class TYPE>
int last_true(int lo, int hi, TYPE &&f)
{
    while (lo + 1 < hi)
    {
        /*
        BINARY SEARCH ALGORITHM IMPLEMENTATION:
        1. Invariant: f(lo) == true, f(hi) == false
        2. Decide Interval: ans belongs in [lo, hi)
        3. Decide stop: We stop when we can't shrink further i.e. lo + 1 == h
        4. Choose mid so that progress is guaranteed: mid = lo + ((hi - lo) >> 1)
        5. Update while preserving the invariant
        6. Write code mechanicallu after framing the idea mathematically
        */
        int mid = lo + ((hi - lo) >> 1);
        if (f(mid))
            lo = mid;
        else
            hi = mid;
    }

    return lo;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> arr(n);
    for (int &elt : arr)
        cin >> elt;
    sort(arr.begin(), arr.end());

    // IMP: +1 is required to maintain the invariant that hi == false
    cout << last_true(arr[n >> 1], arr[n >> 1] + k + 1, [&](int x)
                      {
        long long ops_needed = 0; // IMP: SINCE WE ARE WRITING A GENERAL FUNCTION SO ALTHOUGH OPERATIONS AVAILABLE IS INT BUT OPERATIONS NEEDED FOR NUM <= 2e9 IS NOT NECESSARILY AN INT, IT MAY OVERFLOW SO AS DEFENSIVE PROGRAMMING IT IS ALWAYS A GOOD PRACTICE AND MOST POSSIBLY REQUIRED TO USE LONG LONG
        for (int i = n >> 1; i < n; i++)
        ops_needed += max(0, x - arr[i]);
        return ops_needed <= k; })
         << '\n';
    return 0;
}

/*
IDEA OF THE PROBLEM:
To increase median to a value x, we need to make sure that
all values in the 2nd half of the array is greater than or
equal to x. Then we binary search for the maximum possible
median.
Now for a given median value x, the no. of operations
required to riase the median to x is given by,
summation from i = n>>2 to n of max(0, x - arr[i])
If this value is less than or equal to k then x can be the
so our check function returns true otherwise false.
And thus we need to find the last true.
*/
