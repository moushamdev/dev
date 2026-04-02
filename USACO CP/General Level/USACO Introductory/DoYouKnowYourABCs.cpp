// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1059

#include <bits/stdc++.h>
using namespace std;

#define INP_NUM 7
int arr[INP_NUM];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 0; i < INP_NUM; i++)
        cin >> arr[i];

    sort(arr, arr + INP_NUM);

    int a = arr[0], b = arr[1], c = arr[INP_NUM - 1] - a - b;
    cout << a << ' ' << b << ' ' << c << '\n';

    return 0;
}
