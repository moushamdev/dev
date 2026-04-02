#include <bits/stdc++.h>
using namespace std;

#define solution_c

#ifdef solution_a

int main()
{
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        int rows, columns;
        cin >> rows >> columns;

        vector<string> grid(rows);
        for (string &elt : grid)
                cin >> elt;

        int max_perimeter = 0;
        for (int row_start = 0; row_start < rows; row_start++)
        {
                for (int row_end = row_start; row_end < rows; row_end++)
                {
                        for (int column_start = 0; column_start < columns; column_start++)
                        {
                                for (int column_end = column_start; column_end < columns; column_end++)
                                {
                                        bool success = true;
                                        for (int row = row_start; row <= row_end && success; row++)
                                        {
                                                for (int col = column_start; col <= column_end; col++)
                                                {
                                                        if (grid[row][col] == '1')
                                                        {
                                                                success = false;
                                                                break;
                                                        }
                                                }
                                        }

                                        if (success)
                                                max_perimeter = max(max_perimeter, 2 * ((column_end - column_start + 1) + (row_end - row_start + 1)));
                                }
                        }
                }
        }

        cout << max_perimeter << '\n';
        return 0;
}

#endif

#ifdef solution_b

int main()
{
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        int rows, columns;
        cin >> rows >> columns;

        vector<string> grid(rows);
        for (string &elt : grid)
                cin >> elt;

        vector<bool> cols(columns, true);
        int max_perimeter = 0;
        for (int row_start = 0; row_start < rows; row_start++)
        {
                for (int row_end = row_start; row_end < rows; row_end++)
                {
                        for (int col = 0; col < columns; col++)
                        {
                                if (grid[row_end][col] == '1')
                                {
                                        cols[col] = false;
                                }
                        }

                        int current = 0;
                        int best = 0;
                        for (int i = 0; i < columns; i++)
                        {
                                if (cols[i])
                                        current++;
                                else
                                {
                                        best = max(best, current);
                                        current = 0;
                                }
                        }

                        best = max(best, current);

                        max_perimeter = max(max_perimeter, best > 0 ? 2 * (best + (row_end - row_start + 1)) : 0); // IMP DEBUG TO HANDLE BEST = 0
                }
                fill(cols.begin(), cols.end(), true);
        }

        cout << max_perimeter << '\n';
        return 0;
}

#endif

#ifdef solution_c

int main()
{
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        int rows, columns;
        cin >> rows >> columns;

        vector<string> grid(rows);
        for (string &elt : grid)
                cin >> elt;

        vector<int> height(columns, 0);
        int max_perimeter = 0;
        for (int row_end = 0; row_end < rows; row_end++)
        {
                for (int col = 0; col < columns; col++)
                {
                        if (grid[row_end][col] == '0')
                                height[col]++;
                        else
                                height[col] = 0;
                }

                stack<pair<int, int>> st; // height, start_index

                for (int c = 0; c <= columns; c++)
                {
                        int curr_height = c == columns ? 0 : height[c]; // IMPORTANT TO FLUSH IF THE HEIGHTS NEVER DECREASE AND THUS GO TILL END
                        int start = c;
                        while (!st.empty() && st.top().first > curr_height) // IMP TO HANDLE THIS USING WHILE LOOP AND NOT SIMPLE IF ELSE CONDITION
                        {
                                start = st.top().second; // THE SMALLER RECTANGLE THAT IS TO BE PUSHED CAN EXTEND TILL THIS END TOO
                                max_perimeter = max(max_perimeter, 2 * (st.top().first + (c - st.top().second)));
                                st.pop();
                        }

                        st.push({curr_height, start});
                }
        }

        cout << max_perimeter << '\n';
        return 0;
}

#endif

/*
COMMON POINTS:

1. Approaches to solve this problem:
        a> Loop over all rows and columns (r1, r2, c1, c2) and thus for all possible rectangles find if it is composed of all 0s if so find perimeter and track maximum possible perimeter ((n^2)(m^2))
        b> Fix r1 and r2, thus getting the height, if all the cells of the column in [r1, r2] are 0s then mark the column to be say true and false otherwise and find longest continuous true columns and find resulting perimeter, repeat for all possible pairs of rows ((n^2)m), reset column information only after each row_start and not row_end thus reusing the information
        c>

2. For taking input number where each digit represent somethign but not space separated you can use string and identify as string[index]

3. Similar seeming approaches might actually be asymptotically different algorithms so check properly

SOLUTION B:
4. Using flag method for getting out of multiple loops
5. Using std::fill is although asymptotically equivalent to creating the vector everytime in the loop but in wall clock time sense it is a little faster
6. Syntax for filling is -> std::fill(cols.begin(), cols.end(), true);
7. Handle edge cases very effectively for complicated solutions

SOLUTION C:
8. Use stack when we constantly need to push values based on last value pushed
9. vector<int> height(columns, 0); DO this don't relie on auto intialize to 0 if this initialization to 0 is absolutely necessary
10. Check if stack is empty before checking or operating on its elements, like while(!st.empty && st.top().....)
11. In these looping processes often there are cases to be handled where the loop goes till end without probable stoopping and thus that edge case towards end needs to be addressed either somehow at the end or inside the loop making the ending condition maybe <= instead of <
*/
