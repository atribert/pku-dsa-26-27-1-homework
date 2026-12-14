#include <iostream>
#include <vector>
#include <deque>

using namespace std;

int main()
{
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    deque<int> q;
    for (int i = 0; i < n; i++)
    {
        if (!q.empty() && q.front() <= i - k)
        {
            q.pop_front();
        }
        while (!q.empty() && a[q.back()] >= a[i])
        {
            q.pop_back();
        }
        q.push_back(i);

        if (i >= k - 1)
        {
            if (i > k - 1)
                cout << " ";
            cout << a[q.front()];
        }
    }
    cout << endl;

    q.clear();
    for (int i = 0; i < n; i++)
    {
        if (!q.empty() && q.front() <= i - k)
        {
            q.pop_front();
        }
        while (!q.empty() && a[q.back()] <= a[i])
        {
            q.pop_back();
        }
        q.push_back(i);

        if (i >= k - 1)
        {
            if (i > k - 1)
                cout << " ";
            cout << a[q.front()];
        }
    }
    cout << endl;

    return 0;
}