#include <bits/stdc++.h>
using namespace std;

template <typename T>
class SqrtDecomposition
{
private:
    int n;          // size of the array
    int block_size; // size of each block ≈ sqrt(n)
    int num_blocks; // total number of blocks

    vector<T> arr;
    vector<T> block;

public:
    SqrtDecomposition(const vector<T> &input) : n(input.size()), block_size(sqrt(n) + 1), num_blocks((n + block_size - 1) / block_size), arr(input), block(num_blocks, 0)
    {
        for (int i = 0; i < n; i++)
            block[i / block_size] += arr[i];
    }

    void update(int ind, T val)
    {
        int block_id = ind / block_size;
        block[block_id] += val - arr[ind];

        arr[ind] = val;
    }

    T query(int l, int r)
    {
        T result = 0;

        int start_block = l / block_size;
        int end_block = r / block_size;

        if (start_block == end_block)
            for (int i = l; i <= r; i++)
                result += arr[i];
        else
        {
            int end_of_block = (start_block + 1) * block_size - 1;
            for (int i = l; i <= min(r, end_of_block); i++)
                result += arr[i];

            for (int b = start_block + 1; b < end_block; b++)
                result += block[b];

            int start_of_block = end_block * block_size;
            for (int i = start_of_block; i <= r; i++)
                result += arr[i];
        }

        return result;
    }
};
