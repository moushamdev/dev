// Problem Link: https://www.spoj.com/problems/EKO/

#include <bits/stdc++.h>
using namespace std;

#define solution_WITHOUT_SORTING

// DOUBT IN THIS SOLUTION -> WA
#ifdef solution_USACO

template <class TYPE>
int last_true(int lo, int hi, TYPE &&f)
{
    /*
    Invariant:
      1. for all i <= lo, f(i) = true
      2. for all i >= hi, f(i) = false
    */

    while (lo + 1 < hi) // IMP: CHECK IF EVERY STEP REDUCES THE SEARCH SPACE, ESPECIALLY WHEN hi = lo + 1;
    {
        int mid = lo + ((hi - lo) >> 1);
        if (f(mid))
            lo = mid;
        else
            hi = mid;
    }

    /*
    ALTERNATE IMPLEMENTATION:
    while (lo < hi)
    {
        int mid = lo + (hi - lo + 1) / 2; // ⬅ RIGHT bias
        if (f(mid))
            lo = mid;        // mid is true → move lo up
        else
            hi = mid - 1;    // mid is false → move hi down
    }
    */

    return lo;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;       // No. of trees
    long long M; // Amount of wood required
    cin >> N >> M;
    vector<int> heights(N);
    for (int &elt : heights)
        cin >> elt;

    sort(heights.begin(), heights.end());
    vector<long long> pref(N); // IMP: TAKE INTO ACCOUNT INTEGER OVERFLOW
    partial_sum(heights.rbegin(), heights.rend(), pref.rbegin());

    cout << last_true(0, heights[N - 1] + 1, [&](int height)
                      {
                        if (height == heights[N - 1] + 1) return false;
        auto it = upper_bound(heights.begin(), heights.end(), height);
        if (it == heights.end())
            return 0 >= M;
        // int index = it - heights.begin(); IMP: GET INDEX FROM ITERATOR OR USE std::distance (NOTE: CALL IN FORWARD DIRECTION ONLY)
        if (pref[distance(heights.begin(), it)] - 1LL * height * distance(it, heights.end()) >= M) return true; // IMP: USE 1LL FOR NOT OVERFLOW -> IN FACT FOR ANY ARITHMETIC OPERATION CHECK WHAT DATATYPE NEEDED TO PREVENT OVERFLOW
        else return false; })
         << '\n';

    return 0;
}

#endif

#ifdef solution_SIMPLER

const int N = 1e6 + 10;
int n;
long long m;
long long trees[N];

bool isWoodSufficient(int h)
{
    long long wood = 0;
    for (int i = 0; i < n; ++i)
        if (trees[i] >= h)
            wood += trees[i] - h;
    return wood >= m;
}

int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> trees[i];
    long long lo = 0, hi = 1e9, mid;
    // Didn't sort as we are looping throughout the array

    while (hi - lo > 1)
    {
        mid = (hi + lo) / 2;
        if (isWoodSufficient(mid))
            lo = mid;
        else
            hi = mid - 1;
    }
    if (isWoodSufficient(hi))
        cout << hi << endl;
    else
        cout << lo << endl;
    return 0;
}

#endif

#ifdef solution_WITHOUT_SORTING

template <class TYPE>
int last_true(int lo, int hi, TYPE &&f)
{
    /*
    Invariant:
      1. for all i <= lo, f(i) = true
      2. for all i >= hi, f(i) = false
    */

    while (lo + 1 < hi) // IMP: CHECK IF EVERY STEP REDUCES THE SEARCH SPACE, ESPECIALLY WHEN hi = lo + 1;
    {
        int mid = lo + ((hi - lo) >> 1);
        if (f(mid))
            lo = mid;
        else
            hi = mid;
    }

    /*
    ALTERNATE IMPLEMENTATION:
    while (lo < hi)
    {
        int mid = lo + (hi - lo + 1) / 2; // ⬅ RIGHT bias
        if (f(mid))
            lo = mid;        // mid is true → move lo up
        else
            hi = mid - 1;    // mid is false → move hi down
    }
    */

    return lo;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;       // No. of trees
    long long M; // Amount of wood required
    cin >> N >> M;
    vector<int> heights(N);
    for (int &elt : heights)
        cin >> elt;

    int maxH = *max_element(heights.begin(), heights.end());
    cout << last_true(0, maxH + 1, [&](int height)
                      {
    long long wood = 0;
    for (int x : heights)
        if (x > height)
            wood += x - height;
    return wood >= M; })
         << '\n';

    return 0;
}

#endif