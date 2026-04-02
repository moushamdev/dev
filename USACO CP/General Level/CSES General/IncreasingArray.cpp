// Problem Link: https://cses.fi/problemset/task/1094

#include <bits/stdc++.h>
using namespace std;

constexpr int MAXN((int)2e5);
int arr[MAXN];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int temp = 0;
    unsigned long long steps = 0;
    for (int i = 0; i < n; i++)
    {
        int curr;
        cin >> curr;

        if (curr < temp)
        {
            steps += temp - curr;
            curr = temp;
        }

        temp = curr;
    }

    cout << steps;
    return 0;
}
