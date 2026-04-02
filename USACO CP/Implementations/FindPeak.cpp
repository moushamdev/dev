#include <bits/stdc++.h>
using namespace std;

#define SOLUTION_A


#ifdef SOLUTION_A

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> arr(n);
    for (int &x : arr) cin >> x;

    int l = 0, r = n - 1;

    while (l < r)
    {
        int mid = l + (r - l) / 2;

        if (arr[mid] < arr[mid + 1])
            l = mid + 1;   // peak is to the right
        else
            r = mid;       // peak is at mid or to the left
    }

    cout << l << '\n';  // index of peak
}


#endif


#ifdef SOLUTION_B

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int size;
    cin >> size;
    if (size <= 0) return 0;
    vector<int> arr(size + 2); // Increases and then decreases
    arr[0] = arr[size + 1] = INT_MIN;
    for (int i = 1; i <= size; i++)
        cin >> arr[i];

    int l = 0, r = size + 1;
    while (l < r)
    {
        int mid = l + (r - l) / 2;
        if (arr[mid] >= arr[mid - 1])
        {
            if (arr[mid] > arr[mid + 1])
            {
                cout << mid << '\n';
                return 0;
            }
            else
                l = mid + 1;
        }
        else
            r = mid - 1;
    }
}

#endif
