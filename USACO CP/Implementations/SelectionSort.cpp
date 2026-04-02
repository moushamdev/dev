#include <bits/stdc++.h>
using namespace std;

void print_vector(vector<int>& arr);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int size;
    cin >> size;
    vector<int> arr(size);
    for (int& elt : arr)
        cin >> elt;

    for (int i = 0; i < size; i++)
    {
        int min_index = i;
        for (int j = i + 1; j < size; j++)
            min_index = arr[min_index] > arr[j] ? j : min_index;
        swap(arr[min_index], arr[i]);
    }

    print_vector(arr);
    return 0;
}

void print_vector(vector<int>& arr)
{
    size_t size_vector = arr.size();
    for (size_t i = 0; i < size_vector; i++)
        cout << arr[i] << (i + 1 == size_vector ? '\n' : ' ');
    return;
}
