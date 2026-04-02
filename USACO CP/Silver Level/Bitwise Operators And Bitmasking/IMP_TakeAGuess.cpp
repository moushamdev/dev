#include <bits/stdc++.h>
using namespace std;

constexpr int DEFENSIVE_CONST = 5;
constexpr int N_MAX = 1e4;
int arr[N_MAX + DEFENSIVE_CONST];

long long sum(int i, int j)
{
    long long bit_or, bit_and;
    cout << "or " << i << ' ' << j << '\n'
         << flush;
    cin >> bit_or;
    cout << "and " << i << ' ' << j << '\n'
         << flush;
    cin >> bit_and;
    return (bit_and << 1) + ((~bit_and) & bit_or);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;      // no. of items and kth smallest no. to be found
    cin >> n >> k; // n >= 3

    // Retrieve first 3 elements
    long long ab = sum(1, 2);
    long long bc = sum(2, 3);
    long long ca = sum(3, 1);
    arr[2] = bc + ab - ca >> 1;
    arr[1] = ab - arr[2];
    arr[3] = ca - arr[1];

    for (int i = 4; i <= n; i++)
        arr[i] = sum(i - 1, i) - arr[i - 1];

    sort(arr + 1, arr + n + 1);
    cout << "finish " << arr[k] << '\n';
    return 0;
}

/*
1. In C++, and, or are reserved keywords
*/