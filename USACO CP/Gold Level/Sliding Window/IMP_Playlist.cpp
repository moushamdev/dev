// Problem Link: https://cses.fi/problemset/task/1141

#include <bits/stdc++.h>
using namespace std;

constexpr int DEFENSIVE_CONST = 5;
constexpr int N_MAX = 2e5;
int a[N_MAX + DEFENSIVE_CONST], ans, n;
set<int> s; // Unordered set could be used but for given constrainst log n is fine as we wanna avoid worst cash hash collisions (which may result to linear and not constant which is worse than logarithmic)

int main()
{
    int r = -1;
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    for (int i = 0; i < n; i++)
    {
        while (r < n - 1 && !s.count(a[r + 1]))
            s.insert(a[++r]);
        ans = max(ans, r - i + 1);
        s.erase(a[i]);
    }
    cout << ans << '\n';
    return 0;
}
