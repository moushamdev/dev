//LINK: https://cses.fi/problemset/task/1623/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int num; // Number of apples
    cin >> num;




    vector<int> weights(num);
    for (int& elt : weights)
        cin >> elt;

    // Bitmask with ith (0-indexed) bit 1 if ith apple is in s1 and 0 otherwise
    long long ans = LLONG_MAX;
    for (int mask = 0; mask < (1 << num); mask++)
    {
        long long sum1 = 0;
        long long  sum2 = 0;

        for (int i = 0; i < num; i++)
        {
            if (mask & (1 << i))
                sum2 += weights[i];
            else
                sum1 += weights[i];
        }
        ans = min(ans, abs(sum1 - sum2));
    }

    cout << ans << '\n';
}
 