#include <bits/stdc++.h>
using namespace std;

class DSU
{
private:
    vector<int> parent;
    int num_comp;

public:
    // We can use move constructor like DSU(const vector<int> &par) : parent(move(par)), sz(vector<int>(par.size(), 1)) {} -> but since its a const lvalue reference so it acts like copy constructor: parent(par)
    // DSU(vector<int> &par) : parent(move(par)), sz(vector<int>(parent.size(), 1)) {} -> This instead moves (NOTE: You can also make a constructor with rvalue reference i.e. &&) -> NOTE: Use parent.size() as after move par.size() isn't guaranteed to eb correct

    DSU(int n) : parent(n), num_comp(n)
    {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int n)
    {
        int root = n;
        while (parent[root] != root)
            root = parent[root];

        while (n != root)
        {
            int p = parent[n];
            parent[n] = root;
            n = p;
        }

        return root;
    }

    void unite(int a, int b)
    {
        a = find(a), b = find(b);
        if (a != b)
        {
            parent[b] = a;
            num_comp--;
        }
    }

    int comp()
    {
        return num_comp;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    DSU st(N);

    while (K--)
    {
        int i, j;
        cin >> i >> j;
        --i, --j;
        st.unite(i, j);
    }

    cout << st.comp() << '\n';

    return 0;
}