#include <iostream>
#include <vector>
#include <stack>
#include <string>

using namespace std;

int main()
{
    int n;
    cin >> n;
    vector<int> target(n);
    for (int i = 0; i < n; i++)
    {
        cin >> target[i];
    }

    vector<string> ops;
    stack<int> st;
    int next_push = 1;

    for (int x : target)
    {
        while (next_push <= n && (st.empty() || st.top() != x))
        {
            st.push(next_push);
            ops.push_back("PUSH " + to_string(next_push));
            ++next_push;
        }

        if (!st.empty() && st.top() == x)
        {
            st.pop();
            ops.push_back("POP " + to_string(x));
        }
        else
        {
            cout << "NO" << endl;
            return 0;
        }
    }

    for (const string &op : ops)
    {
        cout << op << endl;
    }
    return 0;
}