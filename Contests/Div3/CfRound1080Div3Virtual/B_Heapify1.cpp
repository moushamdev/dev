// Problem Link: https://codeforces.com/contest/2195/problem/B

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> arr(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> arr[i];

        bool invalid = false;
        for (int i = 1; i <= n; i += 2)
        {
            vector<int> subarr;
            for (int j = i; j <= n; j <<= 1)
                subarr.emplace_back(arr[j]);

            sort(subarr.begin(), subarr.end());
            for (int j = i, count = 0; j <= n; j <<= 1, count++)
                if (subarr[count] != j)
                {
                    invalid = true;
                    goto end;
                }
        }
    end:
        if (invalid)
            cout << "NO\n";
        else
            cout << "YES\n";
    }

    return 0;
}
