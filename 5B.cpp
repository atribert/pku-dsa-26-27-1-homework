#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

struct Node
{
    char ch;
    Node *left, *right;
    Node(char c, Node *l = nullptr, Node *r = nullptr)
        : ch(c), left(l), right(r) {}
};

int varVal[26]; // 存每个小写字母对应的数值

// 运算符优先级
int prec(char op)
{
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    return 0;
}

// 1. 中缀表达式转逆波兰式
string infixToRPN(const char *expr)
{
    string rpn;
    stack<char> ops;
    for (int i = 0; expr[i] != '\0'; i++)
    {
        char c = expr[i];
        if (islower(c))
        {
            rpn.push_back(c);
        }
        else if (c == '(')
        {
            ops.push(c);
        }
        else if (c == ')')
        {
            while (!ops.empty() && ops.top() != '(')
            {
                rpn.push_back(ops.top());
                ops.pop();
            }
            if (!ops.empty())
                ops.pop(); // 弹出 '('
        }
        else
        {
            while (!ops.empty() && ops.top() != '(' && prec(ops.top()) >= prec(c))
            {
                rpn.push_back(ops.top());
                ops.pop();
            }
            ops.push(c);
        }
    }
    while (!ops.empty())
    {
        rpn.push_back(ops.top());
        ops.pop();
    }
    return rpn;
}

// 2. 由逆波兰式构建表达式树
Node *buildTree(const string &rpn)
{
    stack<Node *> st;
    for (char c : rpn)
    {
        if (islower(c))
        {
            st.push(new Node(c));
        }
        else
        {
            // 注意顺序：先弹出来的是右子树，后弹出来的是左子树
            Node *r = st.top();
            st.pop();
            Node *l = st.top();
            st.pop();
            st.push(new Node(c, l, r));
        }
    }
    return st.top();
}

// 计算树高（单节点高度为 1）
int getHeight(Node *u)
{
    if (!u)
        return 0;
    return 1 + max(getHeight(u->left), getHeight(u->right));
}

// 3. 递归往字符画布上填充节点和斜杠
void drawTree(Node *u, int d, int c, int H, vector<string> &canvas)
{
    if (!u)
        return;
    canvas[2 * d][c] = u->ch;
    if (d == H - 1)
        return; // 已经到达最底层，防止 1 << -1 位移越界

    int dx = 1 << (H - 2 - d);
    if (u->left)
    {
        canvas[2 * d + 1][c - 1] = '/';
        drawTree(u->left, d + 1, c - dx, H, canvas);
    }
    if (u->right)
    {
        canvas[2 * d + 1][c + 1] = '\\';
        drawTree(u->right, d + 1, c + dx, H, canvas);
    }
}

// 4. 递归计算表达式树的值
int evalTree(Node *u)
{
    if (islower(u->ch))
    {
        return varVal[u->ch - 'a'];
    }
    int l = evalTree(u->left);
    int r = evalTree(u->right);
    switch (u->ch)
    {
    case '+':
        return l + r;
    case '-':
        return l - r;
    case '*':
        return l * r;
    case '/':
        return l / r; // C++ 整数除法默认向零截断，符合题意
    }
    return 0;
}

int main()
{
    char expr[60];
    if (scanf("%s", expr) != 1)
        return 0;

    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
    {
        char c;
        int x;
        // %c 前面加一个空格，用来自动跳过上一行的换行符和空白
        scanf(" %c %d", &c, &x);
        varVal[c - 'a'] = x;
    }

    // 第一部分：输出逆波兰式
    string rpn = infixToRPN(expr);
    printf("%s\n", rpn.c_str());

    // 第二部分：建树并输出树形图
    Node *root = buildTree(rpn);
    int H = getHeight(root);
    int rows = 2 * H - 1;
    int cols = (1 << H) - 1;
    vector<string> canvas(rows, string(cols, ' '));

    drawTree(root, 0, (1 << (H - 1)) - 1, H, canvas);

    for (int i = 0; i < rows; i++)
    {
        // 去掉行末多余空格
        while (!canvas[i].empty() && canvas[i].back() == ' ')
        {
            canvas[i].pop_back();
        }
        printf("%s\n", canvas[i].c_str());
    }

    // 第三部分：输出表达式求值结果
    printf("%d\n", evalTree(root));

    return 0;
}