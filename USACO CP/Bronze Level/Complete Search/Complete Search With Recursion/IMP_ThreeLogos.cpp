// Problem Link: https://codeforces.com/problemset/problem/581/D

#include <bits/stdc++.h>
using namespace std;

#define NUM 3
#define DEF '.'
constexpr int id_arr[3]{'A', 'B', 'C'};

struct Logo
{
    int w, h;
    char id;

    bool operator<(const Logo &other) const
    {
        if (w != other.w)
            return w < other.w;
        if (h != other.h)
            return h < other.h;
        return id < other.id;
    }
};

pair<bool, vector<string>> form_arrangement(vector<Logo> len, int side)
{
    sort(len.begin(), len.end());

    do
    {
        vector<string> arrangement(side, string(side, DEF));
        pair<int, int> curr_cell(0, 0);

        for (int i = 0; i < NUM; i++)
            if (curr_cell.first + len[i].w <= side && curr_cell.second + len[i].h <= side)
            {
                pair<int, int> last_cell(curr_cell);
                for (int row = curr_cell.second, ctr = len[i].h; ctr > 0; ctr--, row++)
                    for (int col = curr_cell.first, ctc = len[i].w; ctc > 0; ctc--, col++)
                    {
                        // IMP: CHECK NOT JUST IF THE LOGOS ARE GOING OUT OF SQUARE BUT ALSO IF THE CELLS ARE FILLED WITH LOGOS FROM EARLIER
                        if (arrangement[row][col] == DEF)
                        {
                            arrangement[row][col] = len[i].id;
                            last_cell = {col, row};
                        }
                        else
                            goto CANT_FILL;
                    }

                // WORKS FOR THIS QUESTION BUT ERROR PRONE
                /*
                for (int c = (last_cell.first + 1) % side; c < side; c++)
                    for (int r = 0; r < side; r++)
                        if (arrangement[r][c] == DEF)
                        {
                            curr_cell = {c, r};
                            goto NEXT_LABEL;
                        }
                */

                // BETTER PRACTICE LESS ERROR PRONE -> CAN CHECK ALL NO ISSUE DON'T GO INTO COMPLICATIONS
                // ALSO THIS IS FASTER AS TRAVERSING IN MEMORY IS DAMN FASTER THAN MODULO
                for (int c = 0; c < side; c++)
                    for (int r = 0; r < side; r++)
                        if (arrangement[r][c] == DEF)
                        {
                            curr_cell = {c, r};
                            goto NEXT_LABEL;
                        }

            NEXT_LABEL:;
            }

        for (const string &str : arrangement)
            for (const char &ch : str)
                if (ch == DEF)
                    goto CANT_FILL;

        return {true, {arrangement}};

    CANT_FILL:;
    } while (next_permutation(len.begin(), len.end()));

    return {false, {}};
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Logo> lens(NUM);
    cin >> lens[0].w >> lens[0].h >> lens[1].w >> lens[1].h >> lens[2].w >> lens[2].h;
    for (int i = 0; i < NUM; i++)
        lens[i].id = id_arr[i];

    int num = 0;
    for (auto &l : lens)
        num += l.w * l.h;
    int side = sqrt(num);
    if (side * side != num)
    {
        cout << "-1";
        return 0;
    }

    pair<bool, vector<string>> res = form_arrangement(lens, side);
    if (res.first == true)
    {
        cout << side << '\n';
        for (const string &str : res.second)
        {
            for (const char &ch : str)
                cout << ch;
            cout << '\n';
        }

        return 0;
    }

    int last_grey = 0;
    for (int i = 1, end = 1 << NUM; i < end; i++)
    {
        int current_grey = i ^ (i >> 1);
        int changed_bit = last_grey ^ current_grey;
        int index_to_flip = __builtin_ctz(changed_bit);

        swap(lens[index_to_flip].w, lens[index_to_flip].h);
        res = form_arrangement(lens, side);
        if (res.first == true)
        {
            cout << side << '\n';
            for (const string &str : res.second)
            {
                for (const char &ch : str)
                    cout << ch;
                cout << '\n';
            }

            return 0;
        }
        last_grey = current_grey;
    }

    cout << "-1\n";
    return 0;
}
