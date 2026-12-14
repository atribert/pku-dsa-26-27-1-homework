#include <iostream>
#include <vector>

using namespace std;

long long merge_sort(vector<int> &a, vector<int> &temp, int left, int right)
{
    if (left >= right)
        return 0;

    int mid = left + (right - left) / 2;
    long long count = merge_sort(a, temp, left, mid) + merge_sort(a, temp, mid + 1, right);

    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right)
    {
        if (a[i] <= a[j])
        {
            temp[k++] = a[i++];
        }
        else
        {
            // 左半部分从 i 到 mid 的元素都大于 a[j]，全部构成逆序对
            count += (mid - i + 1);
            temp[k++] = a[j++];
        }
    }

    while (i <= mid)
        temp[k++] = a[i++];
    while (j <= right)
        temp[k++] = a[j++];

    for (int p = left; p <= right; p++)
    {
        a[p] = temp[p];
    }

    return count;
}

int main()
{
    // 解除 cin 与 stdio 的同步，大幅提升大数据量下的输入速度
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0)
    {
        vector<int> que(n);
        vector<int> temp(n); // 提前分配辅助数组，避免递归中反复申请内存
        for (int i = 0; i < n; i++)
        {
            cin >> que[i];
        }
        cout << merge_sort(que, temp, 0, n - 1) << '\n';
    }

    return 0;
}