#include <iostream>
#include <stack>
#include <string>
#include <cctype>

using namespace std;

int priority(char op)
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

void eval(stack<int> &nums, stack<char> &ops)
{
    int b = nums.top();
    nums.pop();
    int a = nums.top();
    nums.pop();
    char op = ops.top();
    ops.pop();

    if (op == '+')
        nums.push(a + b);
    else if (op == '-')
        nums.push(a - b);
    else if (op == '*')
        nums.push(a * b);
    else if (op == '/')
        nums.push(a / b);
}

int calculate(const string &s)
{
    stack<int> nums;
    stack<char> ops;
    int n = s.length();

    for (int i = 0; i < n; ++i)
    {
        if (isdigit(s[i]))
        {
            int val = 0;
            while (i < n && isdigit(s[i]))
            {
                val = val * 10 + (s[i] - '0');
                ++i;
            }
            nums.push(val);
            --i;
        }
        else if (s[i] == '(')
        {
            ops.push('(');
        }
        else if (s[i] == ')')
        {
            while (!ops.empty() && ops.top() != '(')
            {
                eval(nums, ops);
            }
            if (!ops.empty())
                ops.pop();
        }
        else
        {
            while (!ops.empty() && ops.top() != '(' && priority(ops.top()) >= priority(s[i]))
            {
                eval(nums, ops);
            }
            ops.push(s[i]);
        }
    }

    while (!ops.empty())
    {
        eval(nums, ops);
    }

    return nums.top();
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    while (N--)
    {
        string s;
        cin >> s;
        cout << calculate(s) << "\n";
    }

    return 0;
}