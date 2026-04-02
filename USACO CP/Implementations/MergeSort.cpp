#include <bits/stdc++.h>
using namespace std;

void merge_sort(vector<int>& arr, vector<int>& temp, int l, int r)
{
    if (l >= r) return; // Base case, if the array has 0 or 1 element stop already
    int mid = (l + r) >> 1; // Bitwise division

    // Sort each half separately
    merge_sort(arr, temp, l, mid);
    merge_sort(arr, temp, mid + 1, r);

    //Setup pointers for merging
    int i = l, j = mid + 1, k =l;
    // i -> current index in left half
    // j -> current index in right half
    // k -> position in temp[] where we store result

    // Main merge loop
    while (i <= mid && j <= r)
    {
        // Smaller element goes into temp and move the pointer in temp (k) forward
        if (arr[i] <= arr[j]) temp[k++] = arr[i++]; // The <= keeps the algorithm stable
        else temp[k++] = arr[j++];
    }

    // Copy remaining elements (if present) from left or right half, only one of the following loops will actually run
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= r) temp[k++] = arr[j++];

    // Copy back to original array
    for (int p = l; p <= r; p++) arr[p] = temp[p];
    
    return;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int size;
    cin >> size;

    vector<int> arr(size);
    for (int& elt : arr) cin >> elt;

    vector<int> temp(size);
    merge_sort(arr, temp, 0, size-1);

    for (int i = 0; i < size; i++)
        cout << arr[i] << (i + 1 == size ? '\n' : ' ');
    
    return 0;
}
