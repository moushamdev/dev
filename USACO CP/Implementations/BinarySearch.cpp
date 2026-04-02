#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, target;
    cin >> N >> target;
    vector<int> arr(N);
    for (int& elt : arr) cin >> elt;

    sort(arr.begin(), arr.end());

    int L = 0, R = N - 1;
    bool found = false;
    while (L <= R)
    {
        int mid = L + (R - L) / 2;
        if (arr[mid] == target)
        {
            cout << "Index: " << mid << '\n';
            found = true;
        }
        if (arr[mid] < target) L = mid + 1;
        else R = mid - 1;
    }
    if (!found) cout << "Not found!\n";

    return 0;
}
