#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t; // No. of books (1 <= n <= 10^5) and no. of free minutes (1 <= t <= 10^9)
    cin >> n >> t;

    vector<int> books(n); // 1 <= ai <= 10^4
    for (int &elt : books)
        cin >> elt;

    int r = -1, sum = 0, max_books = 0;
    for (int l = 0; l < n; sum -= books[l++])
    {
        while (r + 1 < n && sum + books[r + 1] <= t) sum += books[++r];
        max_books = max(max_books, r - l + 1);
    }

    cout << max_books << '\n';
    return 0;
}
