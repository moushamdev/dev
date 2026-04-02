#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_LEN = 1e3;

#define solution_UsingFunc // Func preferred over hashing

#ifdef solution_UsingFunc

char func(char bracket)
{
    if (bracket == '(')
        return ')';
    if (bracket == '{')
        return '}';
    else
        return ']';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; // no. of strings
    cin >> n;
    while (n--)
    {
        stack<char> brackets;
        string s;
        cin >> s;
        bool working = true;
        for (size_t i = 0; i < s.size(); i++)
        {
            char elt = s[i];
            if (elt == '(' || elt == '{' || elt == '[')
                brackets.emplace(elt);
            else if (!brackets.empty() && elt == func(brackets.top()))
                brackets.pop();
            else
            {
                working = false;
                break;
            }
        }
        if (!brackets.empty())
            working = false;
        cout << (working ? "YES\n" : "NO\n");
    }

    return 0;
}

#endif

#ifdef solution_UsingHashing

unordered_map<char, int> symbols{{'(', -1}, {'{', -2}, {'[', -3}, {')', 1}, {'}', 2}, {']', 3}};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; // no. of strings
    cin >> n;
    while (n--)
    {
        stack<char> brackets;
        string s;
        cin >> s;
        bool working = true;
        for (char &elt : s)
        {
            if (symbols[elt] < 0)
                brackets.emplace(elt);
            else if (!brackets.empty() && !(symbols[elt] + symbols[brackets.top()]))
                brackets.pop();
            else
            {
                working = false;
                break;
            }
        }
        if (!brackets.empty())
            working = false;
        cout << (working ? "YES\n" : "NO\n");
    }

    return 0;
}

#endif
