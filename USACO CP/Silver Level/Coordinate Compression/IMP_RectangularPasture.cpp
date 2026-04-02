#include <bits/stdc++.h>
using namespace std;

constexpr int N_MAX = 2500;       // Max. possible no. of cows
pair<int, int> cows[N_MAX];       // Positions of cows
int prefix[N_MAX + 1][N_MAX + 1]; // Prefix sum

// No. of cows in the rectangle guarded by (x1, y1) which is bottom left corner and (x2, y2) which is top right corner
int num_cows(int x1, int y1, int x2, int y2)
{
    return prefix[x2 + 1][y2 + 1] - prefix[x2 + 1][y1] - prefix[x1][y2 + 1] + prefix[x1][y1];
}

int main()
{
    // Minimize runtime
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Input
    int N; // No. of cows
    cin >> N;
    for (int i = 0; i < N; i++)
        cin >> cows[i].first >> cows[i].second;

    // Coordinate Compression
    sort(cows, cows + N);
    for (int i = 0; i < N; i++)
        cows[i].first = i + 1;
    sort(cows, cows + N, [](auto &a, auto &b)
         { return a.second < b.second; }); // IMP: LAST SORT IS BASED ON SECOND PARAMETER OF THE PAIR AND NOT FIRST SO WHILE ITERATING THROUGH THE SEARCH SPACE TO FORM RECTANGLES WE HAVE TO ITERATE ON SECOND AND CONSIDER FIRST FOR FIXED PAIR OF SECONDS TO FORM THE RECTANGLE
    for (int i = 0; i < N; i++)
        cows[i].second = i + 1; // IMP: MAINTAIN THIS +-1 ALL OVER THE CODE (ESPECIALLY WHERE THEIR IS RELATION/CONVERSIONS BETWEEN cows ARRAY AND prefix ARRAY) -> TO MAINTAIN JUST THINK ABOUT IF I NEED 0-indexed OR 1-indexed AND ACCORDINGLY DO +1 OR -1
    // Fill prefix table
    for (int i = 0; i < N; i++)
        prefix[cows[i].first][cows[i].second]++;
    for (int i = 1; i <= N; i++)
    
        for (int j = 1; j <= N; j++)
            prefix[i][j] += prefix[i - 1][j] + prefix[i][j - 1] - prefix[i - 1][j - 1];

    // Find no. of subsets
    /*
    IMP: IDEA => FIX VERTICALS BY i, j AND THEN LET x1 AND x2 BE THE ABSCISSA OF THE POINTS ON i AND j AND TO MAKE SURE
    EACH SUBSET IS DISTINCT WE NEED TO MAKE SURE, BOTH OF THESE POINTS ARE THERE IN THE CURRENT SUBSET WE COUNT, THUS WE
    CONSIDER AS MANY RECTANGLES AS POSSIBLE BUT MAKING SURE THAT BOTH OF THE POINTS PRESENT, SO WE MAKE LEFT BOUNDARY AT
    OR LEFT OF x1 AND RIGHT BOUNDARY AT OR RIGHT OF x2 AND THUS GET THE NO. OF POSSIBLE COMBINATIONS OF LEFT AND RIGHT
    BOUNDARY AND THUS DISTINCT SUBSETS
    */
    long long ans = 0;
    for (int i = 0; i < N; i++) // lower vetical index
    {
        for (int j = i; j < N; j++) // higher vertical index
        {
            int x1 = min(cows[i].first, cows[j].first) - 1; // lower horiontal index
            int x2 = max(cows[i].first, cows[j].first) - 1; // higher horiontal index
            ans += num_cows(0, i, x1, j) * num_cows(x2, i, N - 1, j);
        }
    }

    // Output
    cout << ans + 1 << '\n'; // IMP: ans + 1 AND NOT ans AS COMPLETELY EMPTY SUBSET INCLUDED WHICH IS NEVER COUNTED IN ans
    return 0;
}
