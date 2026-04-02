// Problem Link: https://cses.fi/problemset/task/1638

#include <bits/stdc++.h>
using namespace std;

constexpr int M((int)1e9 + 7);
constexpr int N_MAX((int)1e3);
constexpr int LEN_MAX(N_MAX * N_MAX); // IMP SILLY MISTAKE: WE CAN'T DO num ^ 2 BY BITWISE OPERATORS, WE CAN DO *2, /2 AND 2^n ONLY

char grid[LEN_MAX];
int id(int x, int y)
{
    return x * N_MAX + y;
}

int prevv[N_MAX];
int curr[N_MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            cin >> grid[id(i, j)];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            curr[j] = (grid[id(i, j)] == '*' ? 0 : (i ? (j ? prevv[j] + curr[j - 1] : prevv[j]) : (j ? curr[j - 1] : 1))) % M; // IMP: DON'T USE += AS WE ARE SWAPPING
        swap(prevv, curr);
    }

    cout << prevv[N - 1] << '\n';
    return 0;
}

/*
1. C-style 2D array is better than flattened vector
2. In normal allocation of std::array it is a stack obj. (it is heap allocated for unique_ptr, etc.)
3. IMP: C-STYLE ARRAY OR EVEN std::array I.E. BASICALLY STATIC ARRAYS CAN'T BE O(1) SWAPPED AS THEY ARE NOT HEAP ALLOCATED, THEIR TYPE DEPENDS ON SIZE AS WELL AS TYPE (EVEN IF SAME SIZE STILL CAN'T BE SWAPPED) (BUT HEAP ALLOCATED ARRAYS LIKE USING new, ETC. CAN BE SWAPPED IN O(1)). BUT STILL PREFER C-STYLE ARRAYS IF ALREADY IN PROGRAM YOU'RE DOING >= O(n) WORK, BUT IF LESS THAN O(N) WORK DOING THEN USE VECTOR AND O(1) SWAP
4. If a function has a certain return type and I return a type which isn't that type but can be implicitly converted in one casting, it will be
5. For complicated ternary operator use parentheses ()
6. There exists std::prev so better not to use it
7. Make sure to use long long whenever you are in doubt of how big the numbers can go
*/
