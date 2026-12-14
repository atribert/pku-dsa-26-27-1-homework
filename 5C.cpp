#include <iostream>
#include <string>

using namespace std;

struct Node
{
    char val;
    int left;
    int right;
};

Node nodes[105];
int last[105];
int cnt;

void preorder(int u)
{
    if (u == 0 || nodes[u].val == '*')
        return;
    cout << nodes[u].val;
    preorder(nodes[u].left);
    preorder(nodes[u].right);
}

void postorder(int u)
{
    if (u == 0 || nodes[u].val == '*')
        return;
    postorder(nodes[u].left);
    postorder(nodes[u].right);
    cout << nodes[u].val;
}

void inorder(int u)
{
    if (u == 0 || nodes[u].val == '*')
        return;
    inorder(nodes[u].left);
    cout << nodes[u].val;
    inorder(nodes[u].right);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    string s;
    for (int t = 0; t < n; ++t)
    {
        cnt = 0;
        while (cin >> s && s != "0")
        {
            int d = s.length() - 1;
            char ch = s[d];

            int cur = ++cnt;
            nodes[cur] = {ch, 0, 0};

            if (d > 0)
            {
                int p = last[d - 1];
                if (nodes[p].left == 0)
                {
                    nodes[p].left = cur;
                }
                else
                {
                    nodes[p].right = cur;
                }
            }
            last[d] = cur;
        }

        if (t > 0)
            cout << '\n';

        int root = (cnt > 0) ? last[0] : 0;
        preorder(root);
        cout << '\n';
        postorder(root);
        cout << '\n';
        inorder(root);
        cout << '\n';
    }

    return 0;
}