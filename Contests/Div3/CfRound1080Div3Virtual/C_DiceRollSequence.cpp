// Problem Link: https://codeforces.com/contest/2195/problem/C

#include <bits/stdc++.h>
using namespace std;

inline bool adjacent(int a, int b) { return a != b && a != 7 - b; }

inline void change(const int ind, vector<int> &arr)
{
    for (int i = 1; i <= 6; i++)
        if (ind > 0 && ind < arr.size() - 1)
            if (adjacent(arr[ind - 1], i) && adjacent(arr[ind + 1], i))
            {
                arr[ind] = i;
                return;
            }
            else if (ind > 0)
                if (adjacent(arr[ind - 1], i))
                {
                    arr[ind] = i;
                    return;
                }
                else if (adjacent(arr[ind + 1], i))
                {
                    arr[ind] = i;
                    return;
                }
}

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

        vector<int> arr(n);
        for (int &elt : arr)
            cin >> elt;

        int ops = 0;
        for (int i = 0, end = n - 1; i < end; i++)
        {
            bool check1 = adjacent(arr[i], arr[i + 1]), check2 = true;
            if (i != n - 2)
                check2 = adjacent(arr[i + 1], arr[i + 2]);

            if (check1)
                continue;
            else if (check2)
            {
                change(i, arr);
                ops++;
            }
            else
            {
                change(i + 1, arr);
                ops++;
            }
        }

        cout << ops << '\n';
    }

    return 0;
}
