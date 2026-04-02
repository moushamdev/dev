// Problem Link: https://judge.yosupo.jp/problem/staticrmq

#include <bits/stdc++.h>
using namespace std;

// Sparese tables are designed for idempotent operations such as min, max, gcd, etc

/*
CORE IDEA:
    1. Sparse tables:
          a. We find the function value and maintain (store) them for ranges of powers of 2
          b. Although there can be a total of n^2 total intervals, but we store only for intervals of size 2^k for some k >= 0
    2. RMQ:
          a. For any given interval, we could divide the interval into powers of 2 intervals and find combined value
          b. But it is again unessential as its fine to overlap so we don't need to perfectly divide into multiple powers of 2 but just 2 divions potentially overlapping
*/
template <typename T> // template <class T> and template <typename T> are completely equivalent in C++
class SparseTable
{
private:
    static constexpr int BIT_SIZE{31};
    int n, LOG;           // size of input array, max. power of 2 needed
    vector<vector<T>> st; // st[k][i] = min on range [i, i + 2^k)

    T combine(T a, T b) { return min(a, b); }

public:
    // IMP: __builtin_clz(0) IS UNDEFINED BEHAVIOR
    SparseTable(const vector<T> &arr) : n(arr.size()), LOG(BIT_SIZE + 1 - __builtin_clz(n)), st(LOG, vector<T>(n)) // Number of layers = floor(log2(n)) + 1 -> floor counts 1 to floor and extra 1 for 0 thus we have < LOG and not <= LOG
    {
        // Base case: intervals of length 1
        for (int i = 0; i < n; i++)
            st[0][i] = arr[i];

        // Build table for larger intervals
        for (int k = 1; k < LOG; k++)
            for (int i = 0; i + (1 << k) <= n; i++)
                st[k][i] = combine(st[k - 1][i],                   // left half
                                   st[k - 1][i + (1 << (k - 1))]); // right half
    }

    T query(int l, int r)
    {
        int len = r - l;
        int k = BIT_SIZE - __builtin_clz(len); // florr(log2(len))

        return combine(st[k][l],             // first block
                       st[k][r - (1 << k)]); // second block
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<long long> a(N);
    for (int i = 0; i < N; i++)
        cin >> a[i];

    SparseTable<long long> rmq(a);

    while (Q--)
    {
        int l, r;
        cin >> l >> r;

        cout << rmq.query(l, r) << '\n';
    }

    return 0;
}
