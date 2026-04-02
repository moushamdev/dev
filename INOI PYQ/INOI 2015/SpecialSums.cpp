// Special Sums - INOI 2015
// Mousham Patra

#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN((int)1e6);
int a[MAXN], b[MAXN];
long long prefix[MAXN];
long long suffix[MAXN];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
        cin >> a[i];
    for (int i = 0; i < N; i++)
        cin >> b[i];

    // i == j version
    long long m = *max_element(a, a + N);

    // i == j + 1 version
    for (int i = 0; i < N - 1; i++)
        m = max((long long)a[i] + a[i + 1], m);

    // i + 1 < j version
    for (int i = 0; i < N - 2; i++)
    {
        long long pre = a[i] + b[i + 1] + a[i + 2];
        m = max(m, pre);
        for (int j = i + 3; j < N; j++)
        {
            pre = pre - a[j - 1] + a[j] + b[j - 1];
            m = max(m, pre);
        }
    }

    // // i < j + 1 version
    // long long early = a[0] + b[1] + a[2];
    // m = max(m, curr);
    // for (int i = 3; i < N; i++)
    //     if (early - a[i-1] + a[i] + b[i-1]);

    // Build prefix sum for i > j
    prefix[0] = a[0];
    for (int i = 1; i < N; i++)
        prefix[i] = max(prefix[i - 1], prefix[i - 1] - a[i - 1] + b[i - 1] + (long long)a[i]);

    // Build suffix sum for i > j
    suffix[N - 1] = a[N - 1];
    for (int i = N - 2; i >= 0; i++)
        suffix[i] = max(suffix[i + 1], suffix[i + 1] - a[i + 1] + b[i + 1] + (long long)a[i]);

    // i > j version
    for (int i = 1; i < N; i++)
        m = max(m, prefix[i - 1] + suffix[i]);

    cout << m;
    return 0;
}
