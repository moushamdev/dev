#include <bits/stdc++.h>
using namespace std;

void prefix_sum(vector<int> &vec);
void prefix_sum(vector<long long> &vec);

int main()
{
    int arr_len, op_len, query_len;
    cin >> arr_len >> op_len >> query_len;

    vector<long long> arr(arr_len + 1);
    for (int i = 1; i <= arr_len; i++)
        cin >> arr[i];

    vector<array<int, 3>> operations(op_len + 1);
    for (int i = 1; i <= op_len; i++)
        cin >> operations[i][0] >> operations[i][1] >> operations[i][2];

    vector<int> operation_count(op_len + 2); // IMP: NOT op_len + 1 AS WE ARE USING INSIDE operation_count[y + 1] SO WE CAN'T GO OUT OF BOUNDS
    for (int query = 1; query <= query_len; query++)
    {
        int x, y;
        cin >> x >> y;
        operation_count[x]++;
        operation_count[y + 1]--;
    }
    prefix_sum(operation_count);

    vector<long long> add(arr_len + 2);
    for (int operate = 1; operate <= op_len; operate++)
    {
        long long product = 1LL * operation_count[operate] * operations[operate][2]; // FPR BIGGER ARITHMETIC LIKE MULTIPLICATION, EXPONENTIATION, ETC, TAKE CARE OF OVERFLOW
        add[operations[operate][0]] += product;
        add[operations[operate][1] + 1] -= product;
    }
    prefix_sum(add);

    for (int last = 1; last < arr_len; last++)
    {
        arr[last] += add[last];
        cout << arr[last] << ' ';
    }
    arr[arr_len] += add[arr_len];
    cout << arr[arr_len] << '\n';

    return;
}

void prefix_sum(vector<int> &vec)
{
    for (size_t i = 1; i < vec.size(); i++)
        vec[i] += vec[i - 1];
    return;
}

void prefix_sum(vector<long long> &vec)
{
    vec[0] = 0;
    for (size_t i = 1; i < vec.size(); i++)
        vec[i] += vec[i - 1];
    return;
}
