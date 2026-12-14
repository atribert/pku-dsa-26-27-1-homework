#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

void readLine(vector<int> &arr)
{
    string line;
    getline(cin, line);
    stringstream ss(line);
    int x;
    while (ss >> x)
    {
        arr.push_back(x);
    }
}

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

vector<int> inorder, postorder;
int pos[65536];
bool isFirst = true;

TreeNode *buildTree(int inl, int inr, int postl, int postr)
{
    if (inl > inr)
    {
        return nullptr;
    }
    int rootval = postorder[postr];
    TreeNode *root = new TreeNode(rootval);
    int k = pos[rootval];
    int lefsize = k - inl;

    root->left = buildTree(inl, k - 1, postl, postl + lefsize - 1);
    root->right = buildTree(k + 1, inr, postl + lefsize, postr - 1);

    return root;
}

void preorder(TreeNode *root)
{
    if (!root)
        return;
    if (!isFirst)
        cout << ' ';
    cout << root->val;
    isFirst = false;

    preorder(root->left);
    preorder(root->right);
}

int main()
{
    readLine(inorder);
    readLine(postorder);

    int n = inorder.size();
    for (int i = 0; i < n; i++)
    {
        pos[inorder[i]] = i;
    }

    TreeNode *root = buildTree(0, n - 1, 0, n - 1);
    preorder(root);
    cout << '\n';

    return 0;
}