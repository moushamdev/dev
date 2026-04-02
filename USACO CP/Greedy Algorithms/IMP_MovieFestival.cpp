// Problem Link: https://cses.fi/alon/task/1629

#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_MOVIE = 2e5;
pair<int, int> arr[MAX_MOVIE];

int main()
{
    // Make I/O faster
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Take input
    int n; // no. of movies
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> arr[i].first >> arr[i].second;

    // IMP: THE PROPERTY ON WHICH WE APPLY GREEDY IS NOT FROM START RATHER THE MINIMUM POSSIBLE END TIME AS POSSIBLE

    // Process
    sort(arr, arr + n, [](const auto &x, const auto &y)
         { return x.second != y.second ? x.second < y.second : x.first < y.first; });
    int busy_till = 0, count = 0;
    for (const auto &elt : arr)
    {
        if (elt.first >= busy_till)
        {
            busy_till = elt.second;
            count++;
        }
    }

    // Output
    cout << count << '\n';
    return 0;
}
