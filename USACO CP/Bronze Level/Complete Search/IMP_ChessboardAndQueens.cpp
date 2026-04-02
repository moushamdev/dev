// LINK: https://cses.fi/problemset/task/1624

#include <bits/stdc++.h>
using namespace std;

#define SQ_CONST 8

#define solutionBackTracking

#ifdef solutionBruteForce

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<bool>> blocked(SQ_CONST, vector<bool>(SQ_CONST)); // True if blocked, false otherwise
    for (int row = 0; row < SQ_CONST; row++)
    {
        string line;
        cin >> line;
        for (int col = 0; col < SQ_CONST; col++)
            blocked[row][col] = line[col] == '*';
    }

    vector<int> queens(SQ_CONST);          // IMP: queens[c] = r means queen in column c is placed in row r
    iota(queens.begin(), queens.end(), 0); // IMP: TO USE next_permutation WE NEED ALL THE NUMBERS, 0, 1, 2, 3, 4, 5, 6, 7 IN LEXICOGRAPHICALLY SORTED ORDER FORM BEGINNING

    int valid_perm = 0;
    do
    {
        bool valid = true;

        // Check if cells are blocked
        for (int col = 0; col < SQ_CONST; col++)
        {
            if (blocked[queens[col]][col])
            {
                valid = false;
                break;
            }
        }

        if (valid)
        {
            vector<bool> diagonal_taken(SQ_CONST * 2 - 1); // IMP: NUMBER OF DIAGONALS OF A SQUARE OF SIDE a IS a * 2 - 1 OF COURSE CONSIDERING THE SINGLE UNIT AT TOP LEFT, BOTTOM LEFT, TOP RIGHT AND BOTTOM RIGHT AS A DIAGONAL EACH TOO
            for (int col = 0; col < SQ_CONST; col++)
            {
                if (diagonal_taken[col + queens[col]]) // IMP: DIAGONALS FROM BOTTOM LEFT TO TOP RIGHT CAN BE CHECKED AS i + j = S AND THE DIAGONALS FROM BOTTOM RIGHT TO TOP LEFT CAN BE CHECKED WITH i - j INSTEAD
                {
                    valid = false;
                    break;
                }
                diagonal_taken[col + queens[col]] = true;
            }
            if (valid)
            {
                fill(diagonal_taken.begin(), diagonal_taken.end(), false); // taken = vector<bool>(SQ_CONST * 2 - 1) also works for reinitializing
                for (int col = 0; col < SQ_CONST; col++)
                {
                    if (diagonal_taken[queens[col] - col + SQ_CONST - 1]) // IMP: col ranges from 0 to 7 and queens[col] ranges from 0 to 7 so queens[col] - col ranges from - 7 to 7 so queens[col] - col + SQ_CONST - 1 is 0 to 14 both inclusive
                    {
                        valid = false;
                        break;
                    }
                    diagonal_taken[queens[col] - col + SQ_CONST - 1] = true;
                }

                if (valid)
                    valid_perm++;
            }
        }
    } while (next_permutation(queens.begin(), queens.end()));

    cout << valid_perm << '\n';
}

#endif

/*
1. Divide and conquer like idea, we simply divide the constraints and take care of them separately and maintain a boolean variable to make sure even if it doesn't pass any single condition it breaks that permutation and next permutation checked
*/

#ifdef solutionBackTracking

// Vectors defined globally instead of passed into functions
vector<bool> covered_row(SQ_CONST);
vector<bool> diagonal_taken1(SQ_CONST * 2 - 1);
vector<bool> diagonal_taken2(SQ_CONST * 2 - 1);

int num_perm = 0;

void generate(vector<vector<bool>> &blocked, int queen_col)
{
    if (queen_col == SQ_CONST)
    {
        num_perm++;
        return;
    }

    // HARDER TO REASON ABOUT:
    /*
    if (queen_col == LAST_QUEEN_INDEX)
    {
        for (int row = 0; row < SQ_CONST; row++)
        {
            if (blocked[row][queen_col] || covered_row[row] || diagonal_taken[queen_col + row] || diagonal_taken[queen_col - row + SQ_CONST - 1])
                continue;
            num_perm++;
        }
        return;
    }
    */
    for (int row = 0; row < SQ_CONST; row++)
    {
        if (blocked[row][queen_col] || covered_row[row] || diagonal_taken1[queen_col + row] || diagonal_taken2[queen_col - row + SQ_CONST - 1])
            continue;
        covered_row[row] = diagonal_taken1[queen_col + row] = diagonal_taken2[queen_col - row + SQ_CONST - 1] = true;
        generate(blocked, queen_col + 1);
        covered_row[row] = diagonal_taken1[queen_col + row] = diagonal_taken2[queen_col - row + SQ_CONST - 1] = false;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<bool>> blocked(SQ_CONST, vector<bool>(SQ_CONST)); // True if blocked, false otherwise
    for (int row = 0; row < SQ_CONST; row++)
    {
        string line;
        cin >> line;
        for (int col = 0; col < SQ_CONST; col++)
            blocked[row][col] = line[col] == '*';
    }

    generate(blocked, 0);

    cout << num_perm;

    return 0;
}

#endif

/*
1. Backtracking requires state mutation:
       a. Mark row as used
       b. Mark diagonals as used
       c. Recurse
       d. Undo the marks
*/
