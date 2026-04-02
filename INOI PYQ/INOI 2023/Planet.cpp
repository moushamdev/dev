// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/INOI2301

#include <bits/stdc++.h>
using namespace std;

// DYNAMIC PROGRAMMING

constexpr int MAXN(2500);

int resources[MAXN + 1];
int weights[MAXN + 1];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= n; i++)
        cin >> resources[i];

    for (int i = 1; i <= n; i++)
        cin >> weights[i];

    // Subtask 1
    if (k == 0)
    {
        cout << (*max_element(weights + 1, weights + n + 1)) * (accumulate(resources + 1, resources + n + 1, 0)) << '\n';
        return 0;
    }

    return 0;
}
